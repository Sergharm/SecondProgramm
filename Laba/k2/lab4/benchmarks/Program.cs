using System.Diagnostics;
using System.Runtime.InteropServices;
using BenchmarkDotNet.Attributes;
using BenchmarkDotNet.Running;

if (args.Length != 0 && args[0] == "--stopwatch")
{
    int threads = 4;
    int characters = 10_000;
    if (args.Length != 1 &&
        (args.Length != 3 || !int.TryParse(args[1], out threads) ||
         !int.TryParse(args[2], out characters) || threads is < 1 or > 256 ||
         characters < 1 || (long)threads * characters > 100_000_000))
    {
        Console.Error.WriteLine("Запуск: --stopwatch [потоки(1–256) символы_на_поток]");
        return 1;
    }

    Console.WriteLine($"Stopwatch, медиана пяти запусков. Потоков: {threads}, символов на поток: {characters}.");
    foreach (var mode in Enum.GetValues<RaceMode>())
    {
        NativeRace.Run(mode, threads, characters);
        var times = new double[5];
        ulong length = 0;
        var stopwatch = new Stopwatch();
        for (int i = 0; i < times.Length; ++i)
        {
            stopwatch.Restart();
            length = NativeRace.Run(mode, threads, characters);
            stopwatch.Stop();
            times[i] = stopwatch.Elapsed.TotalMilliseconds;
        }

        Array.Sort(times);
        Console.WriteLine($"{mode,-11} {times[times.Length / 2],9:F3} мс | длина {length}");
    }
}
else
{
    var summaries = BenchmarkSwitcher.FromAssembly(typeof(RaceBenchmark).Assembly).Run(args);
    if (summaries.Any(summary => summary.Reports.Any(report => !report.Success)))
    {
        return 1;
    }
}

return 0;

public enum RaceMode { Race, Mutex, Semaphore, Barrier, SpinLock, SpinWait, Monitor }

public class RaceBenchmark
{
    [ParamsAllValues]
    public RaceMode Mode { get; set; }

    [Benchmark]
    public ulong GenerateAscii() => NativeRace.Run(Mode, 4, 10_000);
}

internal static class NativeRace
{
    private const string Library = "lab4_race";

    static NativeRace()
    {
        NativeLibrary.SetDllImportResolver(typeof(NativeRace).Assembly, (name, _, _) =>
        {
            var path = Environment.GetEnvironmentVariable("LAB4_RACE_LIBRARY");
            return name == Library && !string.IsNullOrEmpty(path) ? NativeLibrary.Load(path) : IntPtr.Zero;
        });
    }

    [DllImport(Library, EntryPoint = "lab4_run_race", CallingConvention = CallingConvention.Cdecl)]
    private static extern ulong RunNative(RaceMode mode, int threads, int characters);

    internal static ulong Run(RaceMode mode, int threads, int characters)
    {
        var length = RunNative(mode, threads, characters);
        var expected = (ulong)threads * (ulong)characters;
        if (length == 0 || (mode != RaceMode.Race && length != expected))
        {
            throw new InvalidOperationException($"Некорректный результат режима {mode}: {length}.");
        }

        return length;
    }
}
