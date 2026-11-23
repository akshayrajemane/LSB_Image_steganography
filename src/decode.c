#include "decode.h"

int get_output_secret_message_file_path(const char *file_name, char *output_file_path)
{
	char *relative_path;
	char *ext = strchr(file_name, '.');

	if(ext == NULL)
	{
		log_error(get_time_stamp(start_time_s,start_time_ns), "decode.c", "Error, finding the file type.");
		return -1;
	}
	else
	{
		if(!strcmp(ext,".txt"))
		{
			if(WIN32_OS || WIN64_OS)
			{
				relative_path = "\\out\\secret_msg\\txt\\";
			}
	
			if(LIN_OS)
			{
				relative_path = "/out/secret_msg/txt/";
			}
		}
		else
		{
			log_warning(get_time_stamp(start_time_s,start_time_ns), "decode.c", "Unknown file type.");
			return -1;
		}
	}
	
	if(getcwd(output_file_path, MAX_PATH_SIZE) == NULL)
	{
		log_error(get_time_stamp(start_time_s,start_time_ns), "decode.c", "Error, getting the current working directory path.");
		return -1;
	}
	else
	{
		strcat(output_file_path, relative_path);
		strcat(output_file_path, file_name);
		return 0;
	}			
	
}

int decode_secret_message_data(const char *secret_msg_file_path, const char *stego_object_file_path)
{
	//Create & Open the output secret message file in write-binary mode
	FILE *secret_msg_fptr = fopen(secret_msg_file_path, "wb");
	if(secret_msg_fptr == NULL)
	{
		log_error(get_time_stamp(start_time_s,start_time_ns), "decode.c", "Error creating secret message file.");
		return -1;
	}
	//----
	
	//Open the stego object file in read-binary mode.
	FILE *stego_obj_fptr = fopen(stego_object_file_path, "rb");
	if(stego_obj_fptr == NULL)
	{
		log_error(get_time_stamp(start_time_s,start_time_ns), "decode.c", "Error opening stego object file.");
		return -1;
	}
	//----
	
	//IMP: Necessary for 8 byte allignment
	//Put the stego object file pointer at start of actual image pixel data
	fseek(stego_obj_fptr, stego_object_bmp_new_header.file_header.bfOffBits, SEEK_SET);
	//----
	
	//Read stego object file an recover secret message info and secret message data from it
	secret_msg_info_header info_header;
	info_header.file_extension_length = 0;
	info_header.secret_msg_data_size = 0;
	
	int byte_count_magic_string = 0;
	int byte_count_file_extension_length = 0;
	int byte_count_file_extension = 0;
	int byte_count_secret_msg_data_size = 0;
	int byte_count_secret_msg_data = 0;	
	
	uint8_t buff[8];
	char char_byte;
	printf("Reading stego object file ...\n");
	while(fread(buff, sizeof(buff), 1, stego_obj_fptr) == 1)
	{	
		uint8_t get_byte = 0;
		for(int i=7; i>=0; i--)
		{
			get_byte = (get_byte | (buff[i] & 0x01));
			if(i>0)
			{
				get_byte = get_byte << 1;
			} 
		}
		char_byte = get_byte;
		//printf("get byte is %d\n", get_byte);
		//printf("char byte is %c\n", char_byte);
		
		//Recover magic string #*
		if(byte_count_magic_string < 2)
		{
			info_header.magic_string[byte_count_magic_string] = char_byte;
			byte_count_magic_string++;
			continue;
		}
		if(byte_count_magic_string == 2)
		{
			info_header.magic_string[byte_count_magic_string] = '\0';
			if(!strcmp(info_header.magic_string, "#*"))
			{
				log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "Successfully found the magic string #* in stego object file.");
			}
			log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "Successfully read the %d bytes of file extension infomation from stego object file.", byte_count_magic_string);
			byte_count_magic_string++;
		}
		//----
		
		//Recover file extension length
		if(byte_count_file_extension_length < 4)
		{
			info_header.file_extension_length = (info_header.file_extension_length | (get_byte & 0xFF));
			if(byte_count_file_extension_length < 3)
			{
				info_header.file_extension_length = info_header.file_extension_length << 8;
			}
			byte_count_file_extension_length++;
			continue;
		}
		if(byte_count_file_extension_length == 4)
		{
			log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "Successfully read the %d bytes of file extension length infomation from stego object file.", byte_count_file_extension_length);
			byte_count_file_extension_length++;
		}
		//----
		
		//Recover file extension
		if((uint32_t)byte_count_file_extension < info_header.file_extension_length)
		{
			info_header.file_extension[byte_count_file_extension] = char_byte;
			byte_count_file_extension++;
			continue;
		}
		if((uint32_t)byte_count_file_extension == info_header.file_extension_length)
		{
			info_header.file_extension[byte_count_file_extension] = '\0';
			log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "Successfully read the %d bytes of file extension infomation from stego object file.", byte_count_file_extension);
			byte_count_file_extension++;
		}
		//----
		
		//Recover secret message data size
		if(byte_count_secret_msg_data_size < 8)
		{
			info_header.secret_msg_data_size = (info_header.secret_msg_data_size | (get_byte & 0xFF));
			if(byte_count_secret_msg_data_size < 7)
			{
				info_header.secret_msg_data_size = info_header.secret_msg_data_size << 8;
			}
			byte_count_secret_msg_data_size++;
			continue;
		}
		if(byte_count_secret_msg_data_size == 8)
		{
			log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "Successfully read the %d bytes of secret message data size infomation from stego object file.", byte_count_secret_msg_data_size);
			byte_count_secret_msg_data_size++;
		}
		//----
		
		//Recover secret message data
		if((uint64_t)byte_count_secret_msg_data < info_header.secret_msg_data_size)
		{
			if(fwrite(&char_byte, sizeof(char_byte), 1, secret_msg_fptr) == 1)
			{
				//Supressed this as it floods the log file
				//log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Successfully write the %lld bytes of infomation to stego object file.", sizeof(char_byte));
			}
			byte_count_secret_msg_data++;
			continue;
		}
		if((uint64_t)byte_count_secret_msg_data == info_header.secret_msg_data_size)
		{
			log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "Successfully read the %d bytes of secret message data infomation from stego object file.", byte_count_secret_msg_data);
			byte_count_secret_msg_data++;
			break;
		}
		//----
		
	}
	
	printf("Finished reading stego object file.\n");
	fclose(stego_obj_fptr);
	fclose(secret_msg_fptr);
	//----
	
	//Print secret message info recovered from stego object file
	log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "----------------Information received from stego object file-------------------- ");
	log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "magic_string = %s", info_header.magic_string);
	log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "file_extension_length = %d", info_header.file_extension_length);
	log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "file_extension = %s", info_header.file_extension);
	log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "secret_msg_data_size = %lld", info_header.secret_msg_data_size);
	log_info(get_time_stamp(start_time_s,start_time_ns), "decode.c", "--------------------------------------------------------------------------------");
	//----
	
	return 0;
}
