package textio

import (
	"encoding/binary"
	"errors"
	"math"
	"os"
	"path/filepath"
)

const (
	binarySignature  = "LR3B"
	binaryHeaderSize = len(binarySignature) + 1 + 8 // Сигнатура, тип и число записей (uint64).
	binaryLengthSize = 4                            // Длина записи (uint32).
)

// Коды типов совпадают с кодами в C++ версии лабораторной работы.
var binaryKindIDs = map[string]byte{
	"array": 'A', "forward-list": 'F', "doubly-list": 'L', "stack": 'K', "queue": 'Q',
	"hash": 'H', "avl": 'V', "tree": 'T', "set": 'S', "open-linear": 'O', "open-double": 'P',
}

// SaveBinary записывает файл LR3B в порядке байтов little-endian.
func SaveBinary(filename, kind string, items []string) error {
	kindID, ok := binaryKindIDs[kind]
	if !ok {
		return errors.New("unknown Lab 3 file type")
	}
	data := append([]byte(binarySignature), kindID)
	data = binary.LittleEndian.AppendUint64(data, uint64(len(items)))
	for _, item := range items {
		if uint64(len(item)) > math.MaxUint32 {
			return errors.New("record is too long for a Lab 3 file")
		}
		data = binary.LittleEndian.AppendUint32(data, uint32(len(item)))
		data = append(data, item...)
	}

	// Готовый файл заменяет предыдущий только после успешной записи.
	temp, err := os.CreateTemp(filepath.Dir(filename), ".lr3b-*")
	if err != nil {
		return err
	}
	defer os.Remove(temp.Name())
	_, writeErr := temp.Write(data)
	closeErr := temp.Close()
	if writeErr != nil {
		return writeErr
	}
	if closeErr != nil {
		return closeErr
	}
	return os.Rename(temp.Name(), filename)
}

// parseBinary разбирает файл после проверки сигнатуры LR3B.
func parseBinary(data []byte) (File, error) {
	if len(data) < binaryHeaderSize {
		return File{}, errors.New("truncated Lab 3 binary header")
	}
	var file File
	for kind, id := range binaryKindIDs {
		if id == data[len(binarySignature)] {
			file.Kind = kind
			break
		}
	}
	if file.Kind == "" {
		return File{}, errors.New("unknown Lab 3 file type")
	}
	count := binary.LittleEndian.Uint64(data[len(binarySignature)+1 : binaryHeaderSize])
	data = data[binaryHeaderSize:]
	if count > uint64(len(data)/binaryLengthSize) {
		return File{}, errors.New("invalid Lab 3 record count")
	}
	file.Items = []string{}
	for range count {
		if len(data) < binaryLengthSize {
			return File{}, errors.New("truncated Lab 3 record length")
		}
		length := binary.LittleEndian.Uint32(data)
		data = data[binaryLengthSize:]
		if uint64(length) > uint64(len(data)) {
			return File{}, errors.New("invalid Lab 3 record length")
		}
		file.Items = append(file.Items, string(data[:length]))
		data = data[length:]
	}
	if len(data) != 0 {
		return File{}, errors.New("unexpected data after Lab 3 records")
	}
	return file, nil
}
