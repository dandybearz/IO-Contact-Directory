#include "myheader.h"
#define len 100

typedef struct node
{
	char name[len];
	char number[len];
	struct node* next;
}node;

node* head = NULL;

void insertPhoneList(char* name, char* num);
void showList();
void searchList(char* target);
void removeNode(char* target);
void changeNode(char* target);
void fileSave();
void fileOpen();


int main()
{
	fileOpen();

	int pick;

	while (1)
	{
		system("cls");
		printf("\t---------------------------------\n");
		printf("\t|\t전화번호 프로그램\t|\n");
		printf("\t---------------------------------\n\n");
		printf(" 1. 연락처 등록\n");
		printf(" 2. 연락처 목록 출력\n");
		printf(" 3. 연락처 검색\n");
		printf(" 4. 연락처 수정\n");
		printf(" 5. 연락처 삭제\n");
		printf(" 0. 프로그램 종료(Auto Save)\n");

		printf("\n 원하시는 프로세스를 선택하세요 : [  ]\b\b\b ");
		scanf("%d", &pick);
		bufferClear();


		char name[len];
		char num[len];
		char target[len];


		switch (pick)
		{
		case 1:
			system("cls");
			printf("-----------------------------------------\n");
			printf("|\t\t연락처 등록\t\t|\n");
			printf("-----------------------------------------\n\n");

			printf("연락처 이름 : ");
			fgets(name, len, stdin);
			removeEnter(name);

			printf("연락처 번호 : ");
			fgets(num, len, stdin);
			removeEnter(num);

			insertPhoneList(name, num);
			break;

		case 2:
			system("cls");
			printf("-----------------------------------------\n");
			printf("|\t\t연락처 목록\t\t|\n");
			printf("-----------------------------------------\n\n");

			showList();
			break;

		case 3:
			system("cls");
			printf("-----------------------------------------\n");
			printf("|\t\t연락처 검색\t\t|\n");
			printf("-----------------------------------------\n\n");

			printf("검색하실 연락처의 이름을 작성하세요 : ");
			fgets(target, len, stdin);
			removeEnter(target);

			searchList(target);
			break;

		case 4:
			system("cls");
			printf("-----------------------------------------\n");
			printf("|\t\t연락처 수정\t\t|\n");
			printf("-----------------------------------------\n\n");

			printf("수정을 원하시는 이름을 작성하세요 : ");
			fgets(target, len, stdin);
			removeEnter(target);

			changeNode(target);

			break;
		case 5:
			system("cls");
			printf("-----------------------------------------\n");
			printf("|\t\t연락처 검색\t\t|\n");
			printf("-----------------------------------------\n\n");

			printf("삭제하실 연락처의 이름을 작성하세요 : ");
			fgets(target, len, stdin);
			removeEnter(target);

			removeNode(target);

			break;
		case 0:
			fileSave();
			return 0;
		}
		system("pause");
	}
	return 0;
}

void insertPhoneList(char* name, char* num)
{
	node* newNode;
	newNode = (node*)malloc(sizeof(node));

	strcpy(newNode->name, name);
	strcpy(newNode->number, num);
	newNode->next = NULL;

	if (head == NULL)
	{
		head = newNode;
		return;
	}

	if (strcmp(name, head->name) < 0)
	{
		newNode->next = head;
		head = newNode;
		return;
	}

	node* prevNode = head;
	node* curNode = head;

	while (curNode->next != NULL)
	{
		curNode = curNode->next;
		if (strcmp(curNode->name, newNode->name) > 0)
		{
			newNode->next = curNode;
			prevNode->next = newNode;
			return;
		}
		prevNode = curNode;
	}
	curNode->next = newNode;

	printf("\n\n\t\t>>>>>\t입력 성공\t<<<<<\t\t\n\n");
}

void showList()
{
	node* curNode = head;
	if (head == NULL)
	{
		printf("\n\n\t\t>>>>>\t등록된 연락처가 없습니다.\t<<<<<\t\t\n\n");
		return;
	}

	while (curNode != NULL)
	{
		printf("%s\n", curNode->name);
		printf("%s\n", curNode->number);
		printf("------------------------\n");
		curNode = curNode->next;
	}
	return;
}

void searchList(char* target)
{
	if (head == NULL)
	{
		printf("\n\n\t\t>>>>>\t등록된 연락처가 없습니다.\t<<<<<\t\t\n\n");
		return;
	}

	node* curNode = head;
	while (curNode != NULL)
	{
		if (strcmp(curNode->name, target) == 0)
		{
			printf("\n----검색완료----\n\n");
			printf("\n연락처 이름 : %s\n", curNode->name);
			printf("\n연락처 번호 : %s\n", curNode->number);
			return;
		}
		curNode = curNode->next;
	}

	printf("\n\n\t\t>>>>>\t검색된 연락처가 없습니다.\t<<<<<\t\t\n\n");
	return;
}

void removeNode(char* target)
{
	node* delNode = head;
	node* prevNode = head;

	if (head == NULL)
	{
		printf("\n\n\t\t>>>>>\t연락처가 없습니다.\t<<<<<\t\t\n\n");
		return;
	}
	if (strcmp(delNode->name, target) == 0)
	{
		head = delNode->next;
		free(delNode);
		printf("\n\n\t\t>>>>>\t 성공 \t<<<<<\t\t\n\n");
		return;
	}

	while (delNode != NULL)
	{
		delNode = delNode->next;
		if (delNode == NULL)
		{
			printf("\n\n\t\t>>>>>\t연락처가 없습니다.\t<<<<<\t\t\n\n");
			return;
		}
		if (strcmp(delNode->name, target) == 0)
		{
			prevNode->next = delNode->next;
			free(delNode);
			printf("\n\n\t\t>>>>>\t 성공\t<<<<<\t\t\n\n");
			return;
		}
		prevNode = delNode;
	}
	return;
}

void changeNode(char* target)
{
	if (head == NULL)
	{
		printf("\n\n\t\t>>>>>\t 수정할 이름이 없습니다.\t<<<<<\t\t\n\n");
		return;
	}

	node* curNode = head;
	while (curNode != NULL)
	{
		if (strcmp(curNode->name, target) == 0)
		{
			printf("\n----검색완료----\n\n");
			printf("\n연락처 이름 : %s\n", curNode->name);
			printf("\n연락처 번호 : %s\n", curNode->number);


			int change;
			printf("\n\n이름 수정(1), 번호 수정(2) : ");
			scanf("%d", &change);
			bufferClear();

			if (change == 1)
			{
				char newName[len];
				printf("\n\n수정하실 이름을 작성해주세요 : ");
				fgets(newName, len, stdin);
				removeEnter(newName);

				char oldNum[len];
				strcpy(oldNum, curNode->number);

				removeNode(target);

				insertPhoneList(newName, oldNum);
				return;

			}
			else if (change == 2)
			{
				char newNum[len];
				printf("\n\n수정하실 번호를 작성해주세요 : ");
				fgets(newNum, len, stdin);
				removeEnter(newNum);

				strcpy(curNode->number, newNum);
				printf("\n\n\t\t>>>>>\t번호 수정 완료\t<<<<<\t\t\n\n");
				return;
			}

			return;
		}
		curNode = curNode->next;
	}

	printf("\n\n\t\t>>>>>\t수정할 이름이 없습니다.\t<<<<<\t\t\n\n");
	return;
}

void fileSave()
{
	node* saveNode = head;

	FILE* fp = fopen("phoneList.txt", "w");
	if (fp == NULL)
	{
		printf("\n\n\t\t FILE save fail\n");
		return;
	}

	while (saveNode != NULL)
	{
		fprintf(fp, "%s %s\n", saveNode->name, saveNode->number);
		saveNode = saveNode->next;
	}

	printf("\n\n\t\t[ phoneList.txt ] 파일에 저장되었습니다.");

	fclose(fp);
}

void fileOpen()
{
	FILE* fp = fopen("phoneList.txt", "r");
	if (fp == NULL)
	{
		printf("\n\n\t\t FILE open fail\n");
		return;
	}
	char name[len];
	char number[len];

	while (fscanf(fp, "%s %s", name, number) != EOF)
	{
		insertPhoneList(name, number);
	}
	printf("파일 로딩 완료\n");
	fclose(fp);
}