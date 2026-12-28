# Arduino Library "BytesBuffer"

## WARNING
**This library depends on changes in the ArduinoCore API that have not been released yet!\
These changes are available in the Github repository https://github.com/TobiasKnauss/ArduinoCore-API. \
A pull request https://github.com/arduino/ArduinoCore-API/pull/271 is waiting for review.**

## Source
This library is available at [Github repository][Github_BytesBuffer] and [PlatformIO registry][PlatformIO_BytesBuffer].

## Description
BytesBuffer is a C++ library for Arduino that provides a single class of the same name.

A `BytesBuffer` is a buffer with predefined size. It can be used either as a linear buffer or as a ring buffer.

A linear buffer is full when the end is reached. Its read and write pointers can not move beyond start or end, they do not wrap around. They may point to the first position after the buffer, when the buffer has been read or written completely.\
Pointer position range: [0...buffer length].\
The amount of data that can be read or written at maximum in a function call equals the buffer size minus the current position of read or write pointer.

A ring buffer is never full. Its read and write pointers wrap around the buffer end (when moving forward) or around the buffer start (when moving backward), therefore, their addresses always point to valid positions in the buffer.\
Pointer position range: [0...buffer length-1].\
The amount of data that can be read or written at maximum in a function call always equals the buffer size.

Each instance of a `BytesBuffer` uses an array internally to store the data. The array size is specified during creation.

## Usage
Create an object of this class to use it.
The constructor of this class is private; a `Create()`-method is used instead, because the creation could fail, which will be indicated by a boolean return value (`true` = success).\
The arguments of `bool Create (...)` are:

- `uint16_t i_DataLength`: The size of the buffer (= the length of the internal array). Allowed values: [1...65500].
- `uint8_t i_DefaultValue`: The byte value that is used to initialize the allocated memory of the array.
- `bool i_IsRingBuffer`: A flag that specifies whether the buffer is a ring buffer (if `true`) or a linear buffer (if `false`).
- `BytesBuffer*& o_pBytesBuffer`: [OUT] A pointer to the created buffer instance. Must be `nullptr` before calling the function; will be a valid pointer after returning from the function if the buffer was created successfully.

Example:
```c++
BytesBuffer* pLinearBuffer = nullptr;
bool isOK = BytesBuffer::Create (20, 0xFF, false, pLinearBuffer)
//  20: the buffer is 20 bytes long.
//  0xFF: all 20 bytes will be set to 0xFF.
//  false: 'linear buffer'.
//  pLinearBuffer: pointer to the created linear buffer instance.

BytesBuffer* pRingBuffer = nullptr;
bool isOK = BytesBuffer::Create (80, 0x00, true, pRingBuffer)
//  80: the buffer is 80 bytes long.
//  0x00: all 80 bytes will be set to 0x00.
//  true: 'ring buffer'.
//  pRingBuffer: pointer to the created ring buffer instance.
```

The properties of the buffer can be queried using various property-like functions:
- `uint16_t get_CurrentReadAddress ()`: returns the relative, zero-based address (index) of the byte that will be read next.
- `uint16_t get_CurrentWriteAddress ()`: returns the relative, zero-based address (index) of the byte that will be written next.
- `uint8_t* get_pData ()`: returns the pointer to the internal array. USE WITH CAUTION!
- `uint16_t get_IsRingBuffer ()`: returns a flag that indicates whether the buffer is a ring buffer (if `true`) or a linear buffer (if `false`).
- `uint16_t get_Length ()`: returns the length of the buffer (number of bytes).

The buffer contains many functions to
- read data from it: `ReadBytesAndMovePtr (...)`, `ReadValueAndMovePtr (...)`.
- write data to it: `WriteBytesAndMovePtr (...)`, `WriteValueAndMovePtr (...)`, `WriteRange_... (...)`.
- change the position of read and write pointers: `MoveReadPointer (...)`, `MoveWritePointer (...)`, `SetReadPointer (...)`, `SetWritePointer (...)`.
- erase the data: `Clear ()`, `Clear_... (...)`.
- print the buffer data for analysis and debugging: `Print (...)`.
- calculate the checksum of selected data in the buffer: `CalcChecksumCRC16_...(...)`.

The read and write functions of the class take no buffer address, because the main purpose is not accessing data at a specific address; a simple array would be better suited for such a task. Instead, the purpose of these functions is reading and writing multiple values (mainly numeric values) in a row, without having to calculate the next address manually, because the address is remembered inside the buffer and automatically incremented according to the size of the read/written value or data.

Almost every function returns a boolean value that indicates the success of the function's execution: `TRUE`, if the function has succeeded; `FALSE`, if it's execution has failed.

### Read data

Data can be read from the buffer
- into numeric values, using `ReadValueAndMovePtr (...)`, which supports `bool`, `uint8_t`, `int8_t`, `uint16_t`, `int16_t`, `uint32_t`, `int32_t`. The functions for numeric types with 2 or 4 bytes can invert the read data before storing it in the value (function argument `bool i_InvertByteOrder`).
- into memory that is specified by a pointer or into another buffer, using `ReadBytesAndMovePtr (...)`. These functions can also invert the read data before storing it in the destination memory or buffer (function argument `bool i_InvertByteOrder`).

### Write data

The functions for writing data are similar to those for reading data, except that the work the other way round.\
Data can be written into the buffer
- from numeric values, using `WriteValueAndMovePtr (...)`, which supports `bool`, `uint8_t`, `int8_t`, `uint16_t`, `int16_t`, `uint32_t`, `int32_t`. The functions for numeric types with 2 or 4 bytes can invert the read data before storing it in the buffer (function argument `bool i_InvertByteOrder`).
- from memory that is specified by a pointer or into another buffer, using `WriteBytesAndMovePtr (...)`. These functions can also invert the read data before storing it in the destination memory or buffer (function argument `bool i_InvertByteOrder`).

Additionally, there are functions to write a specified value to a defined buffer range:
- a given length from a given start address: `WriteRange_From (...)`
- a given length to a given end address: `WriteRange_To (...)`
- from a given start address to a given end address: `WriteRange_FromTo (...)`

The range definition is identical to `Clear_... (...)` and `CalcChecksumCRC16_... (...)`.

### Navigate inside the buffer: edit data pointers

There are different functions for moving the read pointer and write pointer inside the buffer by a given distance or placing it to a given relative address:
- `MoveReadPointer (...)` and `MoveWritePointer (...)` move the read pointer respectively the write pointer by a given number of bytes forward (if > 0) or backward (if < 0).\
  In a linear buffer, the pointer can not move beyond the buffer end or start. Pointer position range: [0...buffer length].\
  In a ring buffer, the pointer wraps around to the buffer start when the end is reached, or vice versa. Pointer position range: [0...buffer length-1].

- `SetReadPointer (...)` and `SetWritePointer (...)` set the read pointer respectively the write pointer to a given relative address (position) inside the buffer.\
  No matter which type of buffer is used, the pointers can not point beyond the buffer end or start.\
  Linear buffer pointer position range: [0...buffer length].\
  Ring buffer pointer position range: [0...buffer length-1].

### Erase data

When data in the buffer is erased, the default byte value that was specified during buffer creation is written into the corresponding memory.\
The data in the buffer can be erased in different ways:
- completely: `Clear ()`
- a given length from a given start address: `Clear_From (...)`
- a given length to a given end address: `Clear_To (...)`
- from a given start address to a given end address: `Clear_FromTo (...)`

The range definition is identical to `WriteRange_... (...)` and `CalcChecksumCRC16_... (...)`.

### Print data

The buffer data can be printed to the given `Stream` in different ways:
- completely: `Print (...)`
- a given length from a given start address: `Print (..., Start, Count, ...)`
A argument `bool i_AppendNewLine` can be set to add a line break.

### Calculate checksum of data

The checksum calculation is done for a specified range in the buffer:
- a given length from a given start address: `Clear_From (...)`
- a given length to a given end address: `Clear_To (...)`
- from a given start address to a given end address: `Clear_FromTo (...)`

The range definition is identical to `Clear_... (...)` and `WriteRange_... (...)`.

## Dependencies
- Arduino

## Notices

### Updates

The github repsitory (link above) may contain newer versions of the library and/or enhancements and corrections in the README.\
Code changes will be published in the PlatformIO registry soon after, but other types of changes may appear delayed because creating a new version number --which is requires for every publication-- is pointless if only the README or other non-code-related files are changed.



[Github_BytesBuffer]: https://github.com/TobiasKnauss/ArduinoLib_BytesBuffer
[PlatformIO_BytesBuffer]: https://registry.piolabs.com/libraries/tobiasknauss/BytesBuffer
