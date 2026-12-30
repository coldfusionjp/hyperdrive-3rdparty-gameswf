// gameswf_stream.h	-- Thatcher Ulrich <tu@tulrich.com> 2003

// This source code has been donated to the Public Domain.  Do
// whatever you want with it.

// A class to handle reading the elements of SWF files.


#ifndef GAMESWF_STREAM_H
#define GAMESWF_STREAM_H


#include "3rdparty/gameswf/src/base/container.h"
//class tu_file;


namespace gameswf
{
	// stream is used to encapsulate bit-packed file reads.
	struct stream : public CFCore::BitStream
	{
		stream(CFFile::IFile* input);
		~stream();

		CFINLINE bool read_bool()				{ return BitStream::readbool();			}
		CFINLINE int read_uint(int bitcount)	{ return (int)BitStream::readuint(bitcount);	}
		CFINLINE int read_sint(int bitcount)	{ return (int)BitStream::readsint(bitcount);	}

		float	read_fixed();
		float	read_float16();
		CFINLINE float	read_float()			{ BitStream::align(); return BitStream::readf32le();	}
		CFINLINE double	read_double()			{ BitStream::align(); return BitStream::readf64le();	}
//		void	align();

		CFINLINE Uint8	read_u8()				{ BitStream::align(); return BitStream::readu8();		}
		CFINLINE Sint8	read_s8()				{ BitStream::align(); return BitStream::reads8();		}
		CFINLINE Uint16	read_u16()				{ BitStream::align(); return BitStream::readu16le();	}
		CFINLINE Sint16	read_s16()				{ BitStream::align(); return BitStream::reads16le();	}
		CFINLINE Uint32	read_u32()				{ BitStream::align(); return BitStream::readu32le();	}
		CFINLINE Sint32	read_s32()				{ BitStream::align(); return BitStream::reads32le();	}

		int     read_variable_count()
		{
			int count = read_u8();
			if (count == 0xFF)
				count = read_u16();
			return count;
		};

		CFINLINE void	read_buf(void *buf, uint size)	{ BitStream::align(); BitStream::readBuf(buf, size); }

		// For null-terminated string.
		char*	read_string();	// reads *and new[]'s* the string -- ownership passes to caller!

		// For string that begins with an 8-bit length code.
		char*	read_string_with_length();	// reads *and new[]'s* the string -- ownership passes to caller!

		int	get_position();
		void	set_position(int pos);
		int	get_tag_end_position();
		int	open_tag();
		void	close_tag();

//		CFFile::IFile*	get_underlying_stream() { return m_input; }

	private:
//		CFFile::IFile*	m_input;
//		Uint8	m_current_byte;
//		Uint8	m_unused_bits;

		array<int>	m_tag_stack;	// position of end of tag
	};


};	// end namespace gameswf


#endif // GAMESWF_STREAM_H


// Local Variables:
// mode: C++
// c-basic-offset: 8 
// tab-width: 8
// indent-tabs-mode: t
// End:
