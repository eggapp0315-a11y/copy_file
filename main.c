#include <windows.h>
#include <stdio.h>
#include <string.h>

// 複製檔案並過濾掉簽名檔
void process_files(const char *source_path, const char *dest_dir) {
    char search_path[MAX_PATH];
    sprintf(search_path, "%s\\*", source_path);

    WIN32_FIND_DATA find_data;
    HANDLE hFind = FindFirstFile(search_path, &find_data);

    if (hFind == INVALID_HANDLE_VALUE) return;

    do {
        if (strcmp(find_data.cFileName, ".") != 0 && strcmp(find_data.cFileName, "..") != 0) {
            
            // 如果是簽名檔，直接跳過
            if (strcmp(find_data.cFileName, ".my_secret_key.txt") == 0) continue;

            char full_source_path[MAX_PATH];
            sprintf(full_source_path, "%s\\%s", source_path, find_data.cFileName);

            if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                // 遞迴處理子資料夾
                process_files(full_source_path, dest_dir);
            } else {
                // 執行複製
                char full_dest_path[MAX_PATH];
                sprintf(full_dest_path, "%s\\%s", dest_dir, find_data.cFileName);
                
                if (CopyFile(full_source_path, full_dest_path, FALSE)) {
                    printf("[+] Downloaded: %s\n", find_data.cFileName);
                }
            }
        }
    } while (FindNextFile(hFind, &find_data));
    FindClose(hFind);
}

// 驗證 USB 身份
int verify_and_start(const char *drive) {
    char key_path[MAX_PATH];
    sprintf(key_path, "%s.my_secret_key.txt", drive);
    
    if (GetFileAttributes(key_path) != INVALID_FILE_ATTRIBUTES) {
        printf("[!] got the USB: \n %s start copy .......\n", drive);
        // 設定本地下載目錄
        process_files(drive, "C:\\Users\\eggap\\Desktop\\CollectedFiles");
        return 1;
    }
    return 0;
}

int main() {
    char drives[1024];
    GetLogicalDriveStrings(sizeof(drives), drives);
    char *p = drives;
    while (*p) {
        if (GetDriveType(p) == DRIVE_REMOVABLE) {
            if (verify_and_start(p)) break;
        }
        p += strlen(p) + 1;
    }
    return 0;
}