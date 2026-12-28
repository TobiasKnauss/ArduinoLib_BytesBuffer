#ifndef BytesBuffer_h
#define BytesBuffer_h

#include <Arduino.h>

// \brief
// A buffer with predefined size that works as a linear buffer or as a ring buffer.
//
// \details
// A buffer with predefined size. It can be used either as a linear buffer or as a ring buffer.
//
// A linear buffer is full when the end is reached. Its read and write pointers can not move beyond
//  start or end, they do not wrap around. They may point to the first position after the buffer,
//  when the buffer has been read or written completely.
//  Pointer position range: [0...buffer length].
//  The amount of data that can be read or written at maximum in a function call equals the buffer
//  size minus the current position of read or write pointer.
//
// A ring buffer is never full. Its read and write pointers wrap around the buffer end (when moving
//  forward) or around the buffer start (when moving backward), therefore, their addresses always
//  point to valid positions in the buffer.
//  Pointer position range: [0...buffer length-1].
//  The amount of data that can be read or written at maximum in a function call always equals the
//  buffer size.
class BytesBuffer
{
//==================== Fields ====================
private:
  //-------------------- static --------------------

  static const uint16_t c_MaxBufferSize = 65500;

  //-------------------- instance --------------------

  uint8_t*  m_pData;
  uint16_t  m_DataLength;
  uint8_t*  m_pCurrentRead;
  uint8_t*  m_pCurrentWrite;
  uint8_t*  m_pAfterData;
  uint8_t   m_DefaultValue;
  bool      m_IsRingBuffer;

//==================== Constructors ====================
public:
  //-------------------- static --------------------

  // \brief Creates a new instance of the BytesBuffer class.
  // \param i_DataLength    The size of the buffer (= the length of the internal array). Allowed values: [1...65500].
  // \param i_DefaultValue  The byte value that is used to initialize the allocated memory of the array.
  // \param i_IsRingBuffer  A flag that specifies whether the buffer is a ring buffer (if `true`) or a linear buffer (if `false`).
  // \param o_pBytesBuffer  [OUT] A pointer to the created buffer instance. Must be `nullptr` before calling the function; will be a valid pointer after returning from the function if the buffer was created successfully.
  // \return True if the instance was created successfully, false otherwise.
  static bool Create (uint16_t      i_DataLength,
                      uint8_t       i_DefaultValue,
                      bool          i_IsRingBuffer,
                      BytesBuffer*& o_pBytesBuffer);

  //-------------------- instance --------------------

  ~BytesBuffer ();

private:
  //-------------------- instance --------------------

  BytesBuffer ( uint8_t*  i_pData,
                uint16_t  i_DataLength,
                uint8_t   i_DefaultValue,
                bool      i_IsRingBuffer);

//==================== Properties ====================
public:
  //-------------------- instance --------------------

  // Returns the relative, zero-based address (index) of the byte that will be read next.
  uint16_t get_CurrentReadAddress ();

  // Returns the relative, zero-based address (index) of the byte that will be written next.
  uint16_t get_CurrentWriteAddress ();

  // Returns the pointer to the internal array. USE WITH CAUTION!
  uint8_t* get_pData ();

  // Returns a flag that indicates whether the buffer is a ring buffer (if `true`) or a linear buffer (if `false`).
  uint16_t get_IsRingBuffer ();

  // Returns the length of the buffer (number of bytes).
  uint16_t get_Length ();

//==================== Public Methods ====================
public:
  //-------------------- instance --------------------

  // Reset the entire buffer to its default value.
  void Clear ();

  // \brief Clear the specified number of bytes in the buffer, starting at the given buffer address.
  // \param i_StartAddress  The relative position in the buffer where clearing starts.
  // \param i_ByteCount     The number of bytes that are cleared.
  // \return True if the buffer was cleared successfully, false otherwise.
  bool Clear_From ( uint16_t  i_StartAddress,
                    uint16_t  i_ByteCount);

  // \brief Clear the specified number of bytes in the buffer, ending at the given buffer address.
  // \param i_EndAddress  The relative position in the buffer where clearing ends. This position is NOT included!
  // \param i_ByteCount   The number of bytes that are cleared.
  // \return True if the buffer was cleared successfully, false otherwise.
  bool Clear_To ( uint16_t  i_EndAddress,
                  uint16_t  i_ByteCount);

  // \brief Clear the buffer, starting and ending at the given buffer addresses.
  // \param i_StartAddress  The relative position in the buffer where clearing starts.
  // \param i_EndAddress    The relative position in the buffer where clearing ends. This position is NOT included! If `start address == end address`, nothing is done.
  // \return True if the buffer was cleared successfully, false otherwise.
  bool Clear_FromTo ( uint16_t  i_StartAddress,
                      uint16_t  i_EndAddress);

  //--------------------------------------------------------------------
  // Pointer editing

  // \brief
  // Move the read-pointer forward or backward by the given number of bytes.
  //
  // In a linear buffer, the pointer can not move beyond the buffer end or start. Pointer position range: [0...buffer length].
  //
  // In a ring buffer, the pointer wraps around to the buffer start when the end is reached, or vice versa. Pointer position range: [0...buffer length-1].
  // \param i_Count  The number of bytes by which the pointer is moved forward (if > 0) or backward (if < 0).
  // \return True if the pointer was moved successfully, false otherwise.
  bool MoveReadPointer (int32_t i_Count = 1);

  // \brief
  // Move the write-pointer forward or backward by the given number of bytes.
  //
  // In a linear buffer, the pointer can not move beyond the buffer end or start. Pointer position range: [0...buffer length].
  //
  // In a ring buffer, the pointer wraps around to the buffer start when the end is reached, or vice versa. Pointer position range: [0...buffer length-1].
  // \param i_Count  The number of bytes by which the pointer is moved forward (if > 0) or backward (if < 0).
  // \return True if the pointer was moved successfully, false otherwise.
  bool MoveWritePointer (int32_t i_Count = 1);

  // \brief
  // Set the read-pointer to the given address.
  //
  // No matter which type of buffer is used, the pointer can not point beyond the buffer end or start. Linear buffer pointer position range: [0...buffer length]. Ring buffer pointer position range: [0...buffer length-1].
  //
  // In a ring buffer, however, the pointer may warp around the buffer end if the wrap option is set.
  // \param i_Address       The relative position in the buffer to which the read-pointer is set.
  // \param i_WrapIfNeeded  Applies only to ring buffers: A flag that specifies whether the pointer should wrap around to the buffer start if the end is reached.
  // \return True if the pointer was set successfully, false otherwise.
  bool SetReadPointer ( uint16_t  i_Address,
                        bool      i_WrapIfNeeded = false);

  // \brief
  // Set the write-pointer to the given address.
  //
  // No matter which type of buffer is used, the pointer can not point beyond the buffer end or start. Linear buffer pointer position range: [0...buffer length]. Ring buffer pointer position range: [0...buffer length-1].
  //
  // In a ring buffer, however, the pointer may warp around the buffer end if the wrap option is set.
  // \param i_Address       The relative position in the buffer to which the write-pointer is set.
  // \param i_WrapIfNeeded  Applies only to ring buffers: A flag that specifies whether the pointer should wrap around to the buffer start if the end is reached.
  // \return True if the pointer was set successfully, false otherwise.
  bool SetWritePointer (uint16_t  i_Address,
                        bool      i_WrapIfNeeded = false);

  //--------------------------------------------------------------------
  // ReadBytesAndMovePtr

  // \brief
  // Read the specified number of bytes from the buffer to the given destination pointer and move the pointer forward.
  //
  // In a linear buffer, the pointer stays at the buffer end when the end is reached.
  //
  // In a ring buffer, the pointer wraps around to the buffer start when the end is reached.
  // \param i_ByteCount        The number of bytes that are read from the buffer.
  // \param i_pDestination     A pointer to the destination memory where the read bytes are stored.
  // \param i_InvertByteOrder  A flag that specifies whether the byte order of the read bytes is inverted or not.
  // \return True if the data was read successfully, false otherwise.
  bool ReadBytesAndMovePtr (uint16_t  i_ByteCount,
                            uint8_t*  i_pDestination,
                            bool      i_InvertByteOrder);

  // \brief
  // Read the specified number of bytes from the buffer to the given destination buffer and move the pointer forward.
  //
  // In a linear buffer, the pointer stays at the buffer end when the end is reached.
  //
  // In a ring buffer, the pointer wraps around to the buffer start when the end is reached.
  // \param i_ByteCount        The number of bytes that are read from the buffer.
  // \param i_pDestination     A pointer to the destination buffer where the read bytes are stored.
  // \param i_InvertByteOrder  A flag that specifies whether the byte order of the read bytes is inverted or not.
  // \return True if the data was read successfully, false otherwise.
  bool ReadBytesAndMovePtr (uint16_t      i_ByteCount,
                            BytesBuffer*  i_pDestination,
                            bool          i_InvertByteOrder);

  //--------------------------------------------------------------------
  // ReadValueAndMovePtr

  // \brief
  // Read a `BOOL` value from the buffer and move the pointer forward.
  //
  // In a linear buffer, the pointer stays at the buffer end when the end is reached.
  //
  // In a ring buffer, the pointer wraps around to the buffer start when the end is reached.
  // \param o_Value  [OUT] The read value.
  // \return True if the value was read successfully, false otherwise.
  bool ReadValueAndMovePtr (bool& o_Value);

  // \brief
  // Read an `UINT8` value from the buffer and move the pointer forward.
  //
  // In a linear buffer, the pointer stays at the buffer end when the end is reached.
  //
  // In a ring buffer, the pointer wraps around to the buffer start when the end is reached.
  // \param o_Value  [OUT] The read value.
  // \return True if the value was read successfully, false otherwise.
  bool ReadValueAndMovePtr (uint8_t& o_Value);

  // \brief
  // Read an `INT8` value from the buffer and move the pointer forward.
  //
  // In a linear buffer, the pointer stays at the buffer end when the end is reached.
  //
  // In a ring buffer, the pointer wraps around to the buffer start when the end is reached.
  // \param o_Value  [OUT] The read value.
  // \return True if the value was read successfully, false otherwise.
  bool ReadValueAndMovePtr (int8_t& o_Value);

  // \brief
  // Read an `UINT16` value from the buffer and move the pointer forward.
  //
  // In a linear buffer, the pointer stays at the buffer end when the end is reached.
  //
  // In a ring buffer, the pointer wraps around to the buffer start when the end is reached.
  // \param o_Value            [OUT] The read value.
  // \param i_InvertByteOrder  A flag that specifies whether the byte order of the read value is inverted or not.
  // \return True if the value was read successfully, false otherwise.
  bool ReadValueAndMovePtr (uint16_t& o_Value,
                            bool      i_InvertByteOrder);

  // \brief
  // Read an `INT16` value from the buffer and move the pointer forward.
  //
  // In a linear buffer, the pointer stays at the buffer end when the end is reached.
  //
  // In a ring buffer, the pointer wraps around to the buffer start when the end is reached.
  // \param o_Value            [OUT] The read value.
  // \param i_InvertByteOrder  A flag that specifies whether the byte order of the read value is inverted or not.
  // \return True if the value was read successfully, false otherwise.
  bool ReadValueAndMovePtr (int16_t&  o_Value,
                            bool      i_InvertByteOrder);

  // \brief
  // Read an `UINT32` value from the buffer and move the pointer forward.
  //
  // In a linear buffer, the pointer stays at the buffer end when the end is reached.
  //
  // In a ring buffer, the pointer wraps around to the buffer start when the end is reached.
  // \param o_Value            [OUT] The read value.
  // \param i_InvertByteOrder  A flag that specifies whether the byte order of the read value is inverted or not.
  // \return True if the value was read successfully, false otherwise.
  bool ReadValueAndMovePtr (uint32_t& o_Value,
                            bool      i_InvertByteOrder);

  // \brief
  // Read an `INT32` value from the buffer and move the pointer forward.
  //
  // In a linear buffer, the pointer stays at the buffer end when the end is reached.
  //
  // In a ring buffer, the pointer wraps around to the buffer start when the end is reached.
  // \param o_Value            [OUT] The read value.
  // \param i_InvertByteOrder  A flag that specifies whether the byte order of the read value is inverted or not.
  // \return True if the value was read successfully, false otherwise.
  bool ReadValueAndMovePtr (int32_t&  o_Value,
                            bool      i_InvertByteOrder);

  //--------------------------------------------------------------------
  // MovePtrBackAndReadValue

  // Move the pointer backward and read an UINT8 value from the ring buffer.
  // When the start of the ring buffer is reached, wrap the pointer around to the buffer end.
  bool MovePtrBackAndReadValue (uint8_t& o_Value);

  //--------------------------------------------------------------------
  // WriteBytesAndMovePtr

  // Write the specified number of bytes from the given source pointer to the ring buffer and move the pointer forward.
  // When the end of the ring buffer is reached, wrap the pointer around to the buffer start.
  bool WriteBytesAndMovePtr ( uint16_t  i_ByteCount,
                              uint8_t*  i_pSource,
                              bool      i_InvertByteOrder);

  // Write the specified number of bytes from the given source buffer to the ring buffer and move the pointer forward.
  // When the end of the ring buffer is reached, wrap the pointer around to the buffer start.
  bool WriteBytesAndMovePtr ( uint16_t      i_ByteCount,
                              BytesBuffer*  i_pSource,
                              bool          i_InvertByteOrder);

  //--------------------------------------------------------------------
  // WriteValueAndMovePtr

  // Write a BOOL value into the ring buffer and move the pointer forward.
  // When the end of the ring buffer is reached, wrap the pointer around to the buffer start.
  bool WriteValueAndMovePtr (bool i_Value);

  // Write an UINT8 value into the ring buffer and move the pointer forward.
  // When the end of the ring buffer is reached, wrap the pointer around to the buffer start.
  bool WriteValueAndMovePtr (uint8_t i_Value);

  // Write an INT8 value into the ring buffer and move the pointer forward.
  // When the end of the ring buffer is reached, wrap the pointer around to the buffer start.
  bool WriteValueAndMovePtr (int8_t i_Value);

  // Write an UINT16 value into the ring buffer and move the pointer forward.
  // When the end of the ring buffer is reached, wrap the pointer around to the buffer start.
  bool WriteValueAndMovePtr ( uint16_t  i_Value,
                              bool      i_InvertByteOrder);

  // Write an INT16 value into the ring buffer and move the pointer forward.
  // When the end of the ring buffer is reached, wrap the pointer around to the buffer start.
  bool WriteValueAndMovePtr ( int16_t   i_Value,
                              bool      i_InvertByteOrder);

  // Write an UINT32 value into the ring buffer and move the pointer forward.
  // When the end of the ring buffer is reached, wrap the pointer around to the buffer start.
  bool WriteValueAndMovePtr ( uint32_t  i_Value,
                              bool      i_InvertByteOrder);

  // Write an INT32 value into the ring buffer and move the pointer forward.
  // When the end of the ring buffer is reached, wrap the pointer around to the buffer start.
  bool WriteValueAndMovePtr ( int32_t   i_Value,
                              bool      i_InvertByteOrder);

  //--------------------------------------------------------------------
  // MovePtrBackAndWriteValue

  // Move the pointer backward and write an UINT8 value into the ring buffer.
  // When the start of the ring buffer is reached, wrap the pointer around to the buffer end.
  bool MovePtrBackAndWriteValue (uint8_t i_Value);

  //--------------------------------------------------------------------
  // WriteRange_...

  // Write the given value to the specified number of bytes in the ring buffer, starting at the given buffer address.
  // i_StartAddress:  The relative position in the ring buffer from which on the value is written.
  // i_ByteCount:     The number of bytes that are written in the buffer.
  // i_Value:         The value that is written into the buffer.
  bool WriteRange_From (uint16_t  i_StartAddress,
                        uint16_t  i_ByteCount,
                        uint8_t   i_Value);

  // Write the given value to the specified number of bytes in the ring buffer, ending at the given buffer address.
  // i_EndAddress:    The relative position in the ring buffer up to which the value is written. This position is NOT included!
  // i_ByteCount:     The number of bytes that are written in the buffer.
  // i_Value:         The value that is written into the buffer.
  bool WriteRange_To (uint16_t  i_EndAddress,
                      uint16_t  i_ByteCount,
                      uint8_t   i_Value);

  // Write the given value to the ring buffer, starting and ending at the given buffer addresses.
  // i_StartAddress:  The relative position in the ring buffer from which on the value is written.
  // i_EndAddress:    The relative position in the ring buffer up to which the value is written. This position is NOT included!
  //                  If start address == end address, nothing is done.
  // i_Value:         The value that is written into the buffer.
  bool WriteRange_FromTo (uint16_t  i_StartAddress,
                          uint16_t  i_EndAddress,
                          uint8_t   i_Value);

  // Calculate the checksum of the specified part of the ring buffer.
  // i_StartAddress:  The relative position in the ring buffer from which on the checksum is calculated.
  // i_ByteCount:     The number of bytes for which the checksum is calculated.
  // o_Checksum:      The calculated checksum.
  bool CalcChecksumCRC16_From ( uint16_t  i_StartAddress,
                                uint16_t  i_ByteCount,
                                uint16_t& o_Checksum);

  // Calculate the checksum of the specified part of the ring buffer.
  // i_EndAddress:    The relative position in the ring buffer up to which the checksum is calculated. This position is NOT included!
  // i_ByteCount:     The number of bytes for which the checksum is calculated.
  // o_Checksum:      The calculated checksum.
  bool CalcChecksumCRC16_To ( uint16_t  i_EndAddress,
                              uint16_t  i_ByteCount,
                              uint16_t& o_Checksum);

  // Calculate the checksum of the specified part of the ring buffer.
  // i_StartAddress:  The relative position in the ring buffer from which on the checksum is calculated.
  // i_EndAddress:    The relative position in the ring buffer up to which the checksum is calculated. This position is NOT included!
  //                  If start address == end address, nothing is done.
  // o_Checksum:      The calculated checksum.
  bool CalcChecksumCRC16_FromTo ( uint16_t  i_StartAddress,
                                  uint16_t  i_EndAddress,
                                  uint16_t& o_Checksum);

  // Print the hexadecimal values of all data in the ring buffer to the specified output.
  // i_pOutput:       The output stream that prints the data.
  // i_AppendNewLine: A flag that specifies whether a new-line is printed or not.
  bool Print (Stream* i_pOutput,
              bool    i_AppendNewLine = false);

  // Print the hexadecimal values of the specified part of the ring buffer to the specified output.
  // i_pOutput:       The output stream that prints the data.
  // i_StartAddress:  The relative position in the ring buffer from which on the data is printed.
  // i_ByteCount:     The number of printed bytes.
  // i_AppendNewLine: A flag that specifies whether a new-line is printed or not.
  bool Print (Stream*   i_pOutput,
              uint16_t  i_StartAddress,
              uint16_t  i_ByteCount,
              bool      i_AppendNewLine = false);
};

#endif
