#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ex19.h"
#include <assert.h>

// 怪物攻击函数，减少怪物生命值并判断是否存活
int Monster_attack(void *self, int damage)
{
    assert(self != NULL);
    assert(damage >= 0);

    Monster *monster = self;

    printf("You attack %s with %d!\n", monster->_(description), damage);

    monster->hit_points -= damage;

    if(monster->hit_points > 0) {
        printf("It is still alive.\n");
        return 0;
    } else {
        printf("It is dead!\n");
        return 1;
    }
}

// 怪物初始化函数，设置初始生命值
int Monster_init(void *self)
{
    assert(self != NULL);

    Monster *monster = self;
    monster->hit_points = 10;
    return 1;
}

// 怪物原型对象，包含初始化和攻击方法
Object MonsterProto = {
    .init = Monster_init,
    .attack = Monster_attack
};

// 房间移动函数，根据方向移动到相邻房间
void *Room_move(void *self, Direction direction)
{
    assert(self != NULL);
    assert(direction >= NORTH && direction <= WEST);

    Room *room = self;
    Room *next = NULL;

    if(direction == NORTH && room->north) {
        printf("You go north, into:\n");
        next = room->north;
    } else if(direction == SOUTH && room->south) {
        printf("You go south, into:\n");
        next = room->south;
    } else if(direction == EAST && room->east) {
        printf("You go east, into:\n");
        next = room->east;
    } else if(direction == WEST && room->west) {
        printf("You go west, into:\n");
        next = room->west;
    } else {
        printf("You can't go that direction.");
        next = NULL;
    }

    if(next) {
        assert(next->_(describe) != NULL);
        next->_(describe)(next);
    }

    return next;
}

// 房间攻击函数，如果房间有怪物则攻击怪物
int Room_attack(void *self, int damage)
{
    assert(self != NULL);
    assert(damage >= 0);

    Room *room = self;
    Monster *monster = room->bad_guy;
    

    if(monster) {
        assert(monster->_(attack) != NULL);
        monster->_(attack)(monster, damage);
        return 1;
    } else {
        printf("You flail in the air at nothing. Idiot.\n");
        return 0;
    }
}

// 房间原型对象，包含移动和攻击方法
Object RoomProto = {
    .move = Room_move,
    .attack = Room_attack
};

// 地图移动函数，移动角色到新房间
void *Map_move(void *self, Direction direction)
{
    assert(self != NULL);
    assert(direction >= NORTH && direction <= WEST);

    Map *map = self;

    assert(map->location != NULL);
    Room *location = map->location;

    Room *next = NULL;

    assert(location->_(move) != NULL);
    next = location->_(move)(location, direction);

    if(next) {
        map->location = next;
    }

    return next;
}

// 地图攻击函数，攻击当前房间的怪物
int Map_attack(void *self, int damage)
{
    assert(self != NULL);
    assert(damage >= 0);

    Map* map = self;

    assert(map->location != NULL);
    Room *location = map->location;

    assert(location->_(attack) != NULL);    
    return location->_(attack)(location, damage);
}

// 地图初始化函数，创建房间并设置连接关系
int Map_init(void *self)
{
    assert(self != NULL);

    Map *map = self;

    // 创建四个房间
    Room *hall = NEW(Room, "The great Hall");
    Room *throne = NEW(Room, "The throne room");
    Room *arena = NEW(Room, "The arena, with the minotaur");
    Room *kitchen = NEW(Room, "Kitchen, you have the knife now");
    Room *park = NEW(Room, "The park, with a fountain and monster");

    assert(hall != NULL);
    assert(throne != NULL);
    assert(arena != NULL);
    assert(kitchen != NULL);
    assert(park != NULL);

    // 在竞技场和公园放置怪物
    arena->bad_guy = NEW(Monster, "The evil minotaur");
    park->bad_guy = NEW(Monster, "The wild monster");

    assert(arena->bad_guy != NULL);
    assert(park->bad_guy != NULL);

    // 设置房间连接关系
    hall->north = throne;
    hall->south = park;

    throne->west = arena;
    throne->east = kitchen;
    throne->south = hall;

    arena->east = throne;
    kitchen->west = throne;

    park->west = hall;

    // 设置角色初始位置
    map->start = hall;
    map->location = hall;

    return 1;
}

// 地图原型对象，包含初始化、移动和攻击方法
Object MapProto = {
    .init = Map_init,
    .move = Map_move,
    .attack = Map_attack
};

// 处理用户输入，根据输入执行移动、攻击等操作
int process_input(Map *game)
{
    assert(game != NULL);

    printf("\n> ");

    char ch = getchar();
    getchar(); // eat ENTER

    int damage = rand() % 4;

    switch(ch) {
        case -1:
            printf("Giving up? You suck.\n");
            return 0;
            break;

        case 'n':
            game->_(move)(game, NORTH);
            break;

        case 's':
            game->_(move)(game, SOUTH);
            break;

        case 'e':
            game->_(move)(game, EAST);
            break;

        case 'w':
            game->_(move)(game, WEST);
            break;

        case 'a':
            game->_(attack)(game, damage);
            break;
        case 'l':
            printf("You look around the room.\n");
            assert(game->location != NULL);

            printf("You can go:\n");
            if(game->location->north) printf("NORTH\n");
            if(game->location->south) printf("SOUTH\n");
            if(game->location->east) printf("EAST\n");
            if(game->location->west) printf("WEST\n");
            break;

        default:
            printf("What?: %d\n", ch);
    }

    return 1;
}

// 主函数，初始化地图并循环处理用户输入
int main(int argc, char *argv[])
{
    // 设置随机数种子
    srand(time(NULL));

    // 创建地图对象
    Map *game = NEW(Map, "The Hall of the Minotaur.");
    assert(game != NULL);

    assert(game->location != NULL);
    assert(game->location->_(describe) != NULL);
    
    printf("You enter the ");
    game->location->_(describe)(game->location);

    // 游戏主循环
    while(process_input(game)) {
    }

    return 0;
}
