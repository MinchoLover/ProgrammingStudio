#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int findRoom(int persons[5]){
  int r_num;
  int isFull = 0;
  int i;
  
  for(i=0; i<5; i++) {
    if(persons[i] >= 2) {
      isFull++;
    }
  }
  if(isFull == 5) {
    return -1;
  }

  while(1) {
    r_num = rand() % 5;
    if(persons[r_num] < 2) {
      return r_num + 1;
    }
  }
}

void printReport(char mn[10][20], int mr[10], int mc, char wn[10][20], int wr[10], int wc) {
  int i, j;

  printf("===========================================\n");
  printf("생활관 호실 배정 결과는 다음과 같습니다.\n");
  printf("===========================================\n");

  printf("남학생 명단 (%d명)\n", mc);
  for(i=0; i<mc; i++){
    printf("%d. %s [%d호]\n", i+1, mn[i], mr[i]);
  }

  printf("\n여학생 명단 (%d명)\n", wc);
  for (i = 0; i < wc; i++) {
    printf("%d. %s [%d호]\n", i+1, wn[i], wr[i]);
  }

  printf("\n호실별 배정 명단\n");
  
  for(i=1; i<=5; i++) {
    printf("%d호: ", 100+i);
    for(j=0; j<mc; j++){
      if(mr[j] == 100+i){
        printf("%s ", mn[j]);
      }
    }
    printf("\n");
  }

  for(i=1; i<=5; i++) {
    printf("%d호: ", 200+i);
    for(j=0; j<wc; j++){
      if(wr[j] == 200+i) {
        printf("%s ", wn[j]);
      }
    }
    printf("\n");
  }
}

int main() {
  char m_name[10][20];
  char wName[10][20];
  int m_room[10];
  int wRoom[10];
  
  int m_person[5] = {0,0,0,0,0};
  int w_person[5] = {0,0,0,0,0};
  
  int mCount = 0;
  int wCount = 0;
  
  int menu;
  int temp_room;

  srand((int)time(NULL)); 
  printf("===========================================\n");
  printf("생활관 호실 배정 프로그램\n");
  printf("===========================================\n");

  while(1){
    printf("메뉴 : 1.남학생 등록 2.여학생 등록 0.종료 > ");
    scanf("%d", &menu);

    if(menu == 0){
      break;
    }else if(menu == 1){
      if(mCount >= 10){
        printf("더 이상 등록할 수 없습니다. (정원 초과)\n");
        continue;
      }
      printf("학생 이름은? > ");
      scanf("%s", m_name[mCount]);

      temp_room = findRoom(m_person);

      m_room[mCount] = 100 + temp_room;
      m_person[temp_room - 1] = m_person[temp_room - 1] + 1;

      printf("%s 학생 %d호실 배정되었습니다.\n", m_name[mCount], m_room[mCount]);
      mCount++;

      }else if(menu == 2){
        if(wCount >= 10) {
          printf("더 이상 등록할 수 없습니다. (정원 초과)\n");
          continue;
        }
        printf("학생 이름은? > ");
        scanf("%s", wName[wCount]);

        temp_room = findRoom(w_person);

        wRoom[wCount] = 200 + temp_room;
        w_person[temp_room - 1]++;

        printf("%s 학생 %d호실 배정되었습니다.\n", wName[wCount], wRoom[wCount]);
        wCount++;
    }
  }

  printReport(m_name, m_room, mCount, wName, wRoom, wCount);

  return 0;
}