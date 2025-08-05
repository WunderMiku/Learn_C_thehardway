#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <errno.h>

void Database_close(struct Connection *conn);

// 定义结构体 Address
struct Address {
    int id;
    int set;
    char *name;
    char *email;
	char *detail;
};

// 定义结构体 Database
struct Database {
    int max_data;
    int max_rows;
    struct Address *rows; 
};

// 定义结构体 Connection
struct Connection {
    FILE *file;
    struct Database *db;
};

// 定义 die 函数
// 用途：输出错误信息，并退出程序
void die(struct Connection *conn, const char *message)
{
    if(errno) {
        perror(message);
    } else {
        printf("ERROR: %s\n", message);
    }

	if(conn) {
		Database_close(conn);
	}

    exit(1);
}

// 定义 Address_print 函数
// 用途：输出传入的 Address 结构体的对象 addr 中的信息
void Address_print(struct Address *addr)
{
    printf("%d %s %s %s\n",
            addr->id, addr->name, addr->email, addr->detail);
}

// 定义 Database_load 函数
// 用途：加载文件内容至结构体 conn 中的成员 db 
void Database_load(struct Connection *conn) {
    if (!conn || !conn->file || !conn->db) {
        die(conn, "Invalid connection");
    }
    // 读取 max_data 和 max_rows
    if (fread(&conn->db->max_data, sizeof(int), 1, conn->file) != 1 ||
        fread(&conn->db->max_rows, sizeof(int), 1, conn->file) != 1) {
        die(conn, "Failed to read max_data/max_rows");
    }

	int max_data = conn->db->max_data;
	FILE *file = conn->file;

    // 分配 Address 数组
    conn->db->rows = (Address*)malloc(sizeof(struct Address) * conn->db->max_rows);
    if (!conn->db->rows) {
        die(conn, "Failed to allocate rows");
    }
    // 逐个读取 Address 数据
    for (int i = 0; i < conn->db->max_rows; i++) {
        struct Address *addr = &conn->db->rows[i];
        // 读取 id 和 set
        if (fread(&addr->id, sizeof(int), 1, file) != 1 ||
            fread(&addr->set, sizeof(int), 1, file) != 1) {
            die(conn, "Failed to read address metadata");
        }
        // 读取 name
		addr->name = (char*)malloc(max_data);
		if (!addr->name) {
			die(conn, "Failed to allocate name");
		}
		if (fread(addr->name, max_data, 1, file) != 1) {
			die(conn, "Failed to read name");
		}
        // 读取 email
		addr->email = (char*)malloc(max_data);
		if (!addr->email) {
			die(conn, "Failed to allocate email");
		}
		if (fread(addr->email, max_data, 1, file) != 1) {
			die(conn, "Failed to read email");
		}
		// 读取 detail
		addr->detail = (char*)malloc(max_data);
		if(!addr->detail) {
			die(conn, "Failed to allocate detail");
		}
		if(fread(addr->detail, max_data, 1, file) != 1) {
			die(conn, "Failed to read detail");
		}
    }
}

// 定义 Database_open 函数
// 用途：创建或读取 filename 文件，使其被打开，并存储到 conn 的成员 file
// 同时，若不是创建 filename 文件，则调用 Database_load 函数
struct Connection *Database_open(const char *filename, char mode)
{
    struct Connection *conn = (Connection*)malloc(sizeof(struct Connection));
    if(!conn) die(NULL, "Memory error");

    conn->db = (Database*)malloc(sizeof(struct Database));
    if(!conn->db) die(conn, "Memory error");


    if(mode == 'c') {
        conn->file = fopen(filename, "w");
    } else {
        conn->file = fopen(filename, "r+");

        if(conn->file) {
            Database_load(conn);
        }
    }

    if(!conn->file) die(conn, "Failed to open the file");

    return conn;
}

// 定义 Database_close 函数
// 用途：关闭 conn 对应的文件，并释放成员 db 的空间占用
void Database_close(struct Connection *conn)
{
	if(conn->file) fclose(conn->file);

    if(conn) {   
		if (conn->db) {
        	if (conn->db->rows) {
            	for (int i = 0; i < conn->db->max_rows; i++) {
                	free(conn->db->rows[i].name);  	// 释放每个 name
                	free(conn->db->rows[i].email); 	// 释放每个 email
					free(conn->db->rows[i].detail); 	// 释放每一个 detail
            	}
            	free(conn->db->rows); // 释放 rows 数组
        	}
        	free(conn->db); // 释放 Database
    	}
		
		free(conn);
    }
}

// 定义 Database_write 函数
// 用途：将 conn 的成员 db 的结构体信息写入其 file 对应的文件中 
void Database_write(struct Connection *conn) {
    if (!conn || !conn->file || !conn->db) {
        die(conn, "Invalid connection");
    }
    rewind(conn->file);
    // 写入 max_data 和 max_rows
    if (fwrite(&conn->db->max_data, sizeof(int), 1, conn->file) != 1 ||
        fwrite(&conn->db->max_rows, sizeof(int), 1, conn->file) != 1) {
        die(conn, "Failed to write max_data/max_rows");
    }
    // 写入 Address 数据
    for (int i = 0; i < conn->db->max_rows; i++) {
        struct Address *addr = &conn->db->rows[i];
		
		int max_data = conn->db->max_data;
		FILE *file = conn->file;

        // 写入 id 和 set
        if (fwrite(&addr->id, sizeof(int), 1, file) != 1 ||
            fwrite(&addr->set, sizeof(int), 1, file) != 1) {
            die(conn, "Failed to write address metadata");
        }
        // 写入 name
        if (fwrite(addr->name, max_data, 1, file) != 1) {
            die(conn, "Failed to write name");
        }
        // 写入 email
        if (fwrite(addr->email, max_data, 1, file) != 1) {
            die(conn, "Failed to write email");
        }
		// 写入 detail
		if (fwrite(addr->detail, max_data, 1, file) != 1) {
			die(conn, "Failed to write detail");
		}
    }
    fflush(conn->file);
}

// 定义 Database_create 函数
// 用途：使 conn 的成员 db 的成员 rows[i] 初始化
void Database_create(struct Connection *conn, int max_data, int max_rows)
{
	conn->db->max_data = max_data;
	conn->db->max_rows = max_rows;

	if(!conn->db->rows) conn->db->rows = (Address*)malloc(max_rows * sizeof(struct Address));
	if(!conn->db->rows) die(conn,"Memory error");

	for (int i = 0; i < max_rows; i++) {
		conn->db->rows[i].name = (char*)malloc(max_data);
		conn->db->rows[i].email = (char*)malloc(max_data);
		conn->db->rows[i].detail = (char*)malloc(max_data);
		conn->db->rows[i].set = 0;
		conn->db->rows[i].id = i;
	}
}

// 定义 Database_set 函数
// 用途：为当前 conn 指向的 db 的 指定 id 的 addr 结构体填入信息
void Database_set(struct Connection *conn, int id, const char *name, const char *email, const char *detail)
{
    struct Address *addr = &conn->db->rows[id];
    if(addr->set) die(conn, "Already set, delete it first");

    addr->set = 1;

	// fix : 使用函数 snprintf 来安全的复制字符串
    if (snprintf(addr->name, conn->db->max_data, "%s", name) < 0) {
    	die(conn, "Name copy failed");
	}

    if (snprintf(addr->email, conn->db->max_data, "%s", email) < 0) {
    	die(conn, "Email copy failed");
	}

	if (snprintf(addr->detail, conn->db->max_data, "%s", detail) < 0) {
		die(conn, "detail copy failed");
	}
}

// 定义 Database_get 函数
// 用途：调用 Address_print 函数，输出指定 conn 的指定 id 的 addr 存入的信息 
void Database_get(struct Connection *conn, int id)
{
    struct Address *addr = &conn->db->rows[id];

    if(addr->set) {
        Address_print(addr);
    } else {
        die(conn, "ID is not set");
    }
}

// 定义 Database_delete 函数
// 用途：设置指定 conn 的指定 id 的 addr 的成员 rows[id] 重新初始化
void Database_delete(struct Connection *conn, int id)
{
	free(conn->db->rows[id].name);
	free(conn->db->rows[id].email);
	free(conn->db->rows[id].detail);

    conn->db->rows[id].name = (char*)malloc(conn->db->max_data);
	conn->db->rows[id].email = (char*)malloc(conn->db->max_data);
	conn->db->rows[id].detail = (char*)malloc(conn->db->max_data);
	conn->db->rows[id].set = 0;
	conn->db->rows[id].id = id;
}

// 定义 Database_list 函数
// 用途：调用 Address_print 函数，输出指定 conn 中的所有有效的 addr 的信息
void Database_list(struct Connection *conn)
{
    int i = 0;
    struct Database *db = conn->db;

    for(i = 0; i < conn->db->max_rows; i++) {
        struct Address *cur = &db->rows[i];

        if(cur->set) {
            Address_print(cur);
        }
    }
}

void Database_find(struct Connection *conn, int mode, char* str)
{
	int i = 0;
	struct Database *db = conn->db;

	for(i = 0; i < db->max_rows; i++) {
		if(!db->rows[i].set) {
			continue;
		}
		char *name = db->rows[i].name;
		char *email = db->rows[i].email;
		char *detail = db->rows[i].detail;
		if (!mode) {
			if(!strcmp(name, str)) {
				Address_print(&db->rows[i]); 
			}
		} else if (mode == 1) {
			if (!strcmp(email, str)) {
				Address_print(&db->rows[i]);
			}
		}
		else if (mode == 2) {
			if(strstr(detail, str)) {
				Address_print(&db->rows[i]);
			}
		}
	}
}

int main(int argc, char *argv[])
{
    if(argc < 3) die(NULL, "USAGE: ex17 <dbfile> <action> [action params]");

    char *filename = argv[1];
    char action = argv[2][0];
	int max_data = 512, max_rows = 100;

	if(action == 'c') {
		if(argc == 5) max_data = atoi(argv[3]), max_rows = atoi(argv[4]);
		else
		die(NULL, "USAGE: ex17 <dbfile> c <max_data> <max_rows>");
	}

    struct Connection *conn = Database_open(filename, action);
    int id = 0;
	
	if(action != 'c') {
    	if(argc > 3) id = atoi(argv[3]);
    	if(id >= conn->db->max_rows) die(conn, "There's not that many records.");
		if(id < 0) die(conn, "id Invalid!");
	}

    switch(action) {
        case 'c':
            Database_create(conn, max_data, max_rows);
            Database_write(conn);
            break;

        case 'g':
            if(argc != 4) die(conn, "Need an id to get");

            Database_get(conn, id);
            break;

        case 's':
            if(argc != 7) die(conn, "Need id, name, email, detail to set");

            Database_set(conn, id, argv[4], argv[5], argv[6]);
            Database_write(conn);
            break;

        case 'd':
            if(argc != 4) die(conn, "Need id to delete");

            Database_delete(conn, id);
            Database_write(conn);
            break;

        case 'l':
            Database_list(conn);
            break;

		case 'f':
			if(id == 0 || id == 1 || id == 2) {
				Database_find(conn, id, argv[4]);
			} else {
				printf("id = %d\n", id);
				die(conn, "USAGE: ex17 <dbfile> f <mode>(0 -> name, 1 -> email, 2 -> detail) <search_str>");
			}
			break;

        default:
            die(conn, "Invalid action, only: c=create, g=get, s=set, d=del, l=list, f=find");
    }

    Database_close(conn);

    return 0;
}
