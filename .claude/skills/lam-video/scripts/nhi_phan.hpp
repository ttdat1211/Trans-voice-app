// Windows mặc định đổi byte \n thành \r\n khi ghi ra stdout, làm hỏng khung hình thô. Tắt việc đó.
#pragma once
#ifdef _WIN32
#include <cstdio>
#include <fcntl.h>
#include <io.h>
static const int nhi_phan_ = _setmode(_fileno(stdout), _O_BINARY);
#endif
