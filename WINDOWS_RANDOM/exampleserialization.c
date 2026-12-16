#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

//make sure that there's no element padding, which would interfere with the layout of structures in memory
#pragma pack(1)

typedef struct {
  //lead with known-length data
  unsigned char str;
  unsigned short hp;
  unsigned short hpmax;
  //put variable-length data at the end
  char* name;
} PartyMember;
size_t PARTYMEMBER_POD_SECTION_LENGTH = sizeof(unsigned char) + (sizeof(short) * 2);

void saveString(const char* str, FILE* fp) {
  unsigned int len = strlen(str);
  //record string length
  fwrite(&len, sizeof(unsigned int), 1, fp);
  //record string
  fwrite(str, sizeof(char), len, fp);
}

void loadString(char** pstr, FILE* fp) {
  //get length
  unsigned int len;
  fread(&len, sizeof(unsigned int), 1, fp);

  //allocate and read
  char* str = malloc(len + 1); //allocate an additional byte
  fread(str, sizeof(char), len, fp);
  str[len] = 0; //remember to add the terminating zero

  *pstr = str;
}

void savePartyMember(PartyMember* member, FILE* fp) {
  fwrite(member, PARTYMEMBER_POD_SECTION_LENGTH, 1, fp);
  saveString(member->name, fp);
}

void loadPartyMember(PartyMember* member, FILE* fp) {
  fread(member, PARTYMEMBER_POD_SECTION_LENGTH, 1, fp);
  loadString(&member->name, fp);
}

typedef enum {
  NONE = 0,
  POTION = 1,
  SWORD = 2,
  BACON = 3
} ItemID;

typedef struct {
  unsigned int id;
  unsigned int quantity;
} Item;

typedef struct {
  unsigned int gold;
  int memberCt;
  int itemCt;
  Item* inventory;
  PartyMember* members;
} Party;
size_t PARTY_POD_SECTION_LENGTH = sizeof(unsigned int) + (sizeof(int) * 2);

void saveParty(Party* party, FILE* fp) {
  fwrite(party, PARTY_POD_SECTION_LENGTH, 1, fp);

  //Item is POD, so we can just dump the whole array
  fwrite(party->inventory, sizeof(Item), party->itemCt, fp);

  //Party members have variable length strings, so we need to save them individually
  for(int i = 0; i < party->memberCt; i++) {
    savePartyMember(&party->members[i], fp);
  }
}

void loadParty(Party* party, FILE* fp) {
  fread(party, PARTY_POD_SECTION_LENGTH, 1, fp);

  //allocate for the inventory and just read it all in at once, since it's POD
  party->inventory = malloc(sizeof(Item) * party->itemCt);
  fread(party->inventory, sizeof(Item), party->itemCt, fp);

  //load party members individually since they're non-POD
  party->members = malloc(sizeof(PartyMember) * party->memberCt);
  for(int i = 0; i < party->memberCt; i++) {
    loadPartyMember(&party->members[i], fp);
  }
}

typedef struct {
  unsigned short major;
  unsigned short minor;
} VersionNumber;

const VersionNumber VERSION = { 1, 0 };

typedef struct {
  unsigned int fourcc;
  VersionNumber ver;
} SaveHeader;

void saveGame(Party* party, const char* filename) {
  SaveHeader header;
  header.fourcc = 'SAVF';
  memcpy(&header.ver, &VERSION, sizeof(header.ver));

  FILE* fp = fopen(filename, "wb");
 
  //write header
  fwrite(&header, sizeof(header), 1, fp);

  //write party data
  saveParty(party, fp);

  fclose(fp);
}

void loadGame(Party* party, const char* filename) {
  FILE* fp = fopen(filename, "rb");

  SaveHeader header;
  fread(&header, sizeof(header), 1, fp);

  if(header.fourcc == 'FVAS') {
    printf("Endian mismatch!\n");
    exit(1);
  }

  if(header.fourcc != 'SAVF') {
    printf("Invalid savefile!\n");
    exit(1);
  }

  if(memcmp(&header.ver, &VERSION, sizeof(VERSION)) != 0) {
    printf("Savefile version mismatch!\n");
    exit(1);
  }

  loadParty(party, fp);
}

void addItem(Party* party, ItemID id, unsigned int quant) {
  Item* curItems = party->inventory;

  size_t oldLen = sizeof(Item) * party->itemCt;
  party->itemCt++;
  size_t newLen = sizeof(Item) * party->itemCt;

  Item* newItems = malloc(newLen);
  if(curItems) {
    memcpy(newItems, curItems, oldLen);
  }
 
  newItems[party->itemCt - 1].id = id;
  newItems[party->itemCt - 1].quantity = quant;

  party->inventory = newItems;
  free(curItems);
}

int main(int argc, char** argv) {
  Party a;
  memset(&a, 0, sizeof(a));

  a.gold = 42;
  addItem(&a, BACON, 3);
  addItem(&a, SWORD, 1);
  addItem(&a, POTION, 12);

  a.memberCt = 2;
  a.members = malloc(sizeof(PartyMember) * a.memberCt);

  a.members[0].str = 5;
  a.members[0].hp = 50;
  a.members[0].hpmax = 100;
  a.members[0].name = malloc(5);
  sprintf(a.members[0].name, "Derp");

  a.members[1].str = 15;
  a.members[1].hp = 200;
  a.members[1].hpmax = 200;
  a.members[1].name = malloc(7);
  sprintf(a.members[1].name, "Hamlet");

  saveGame(&a, "save.bin");

  Party b;
  loadGame(&b, "save.bin");

  assert(a.gold == b.gold);

  assert(a.itemCt == b.itemCt);
  for(int i = 0; i < a.itemCt; i++) {
    assert(a.inventory[i].id == b.inventory[i].id);
    assert(a.inventory[i].quantity == b.inventory[i].quantity);
  }

  assert(a.memberCt == b.memberCt);
  for(int i = 0; i < a.memberCt; i++) {
    PartyMember* ma = &a.members[i];
    PartyMember* mb = &b.members[i];
    assert(ma->hp == mb->hp);
    assert(ma->hpmax == mb->hpmax);
    assert(ma->str == mb->str);
    assert(strcmp(ma->name, mb->name) == 0);
  }

  printf("Tested OK!\n");
  return 0;
}