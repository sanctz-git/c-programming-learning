#include <stdio.h> 
#include <string.h>

typedef struct Student 
    {
        char name[20];
        int score;
    } Student;
    
    Student s[105];

 int main()
 {
    int n = 0;
    FILE *fp;

    fp = fopen("contacts.txt", "r");
    if (fp != NULL)
    {
        while (fscanf(fp,"%s %d", s[n].name, &s[n].score) == 2)
            n++;
        fclose(fp);
    }
    
    if (n == 0)
    {
        scanf("%d", &n);
        for (int i = 0; i < n; i++)
        {
            scanf("%s", s[i].name);
            scanf("%d", &s[i].score);
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            if (s[i].score < s[j].score)
            {
                Student t = s[i];
                s[i] = s[j];
                s[j] = t;
            }
        }
    }

    char target[20];
    int found = 0;

    while (1)
    {
        printf("1. 查看全部\n2. 添加\n3. 删除\n4. 查找\n0. 退出\n请选择: ");
        int choice;
        scanf("%d", &choice);
        if (choice == 0) break;

        switch (choice)
        {
        case 1:
            for (int i = 0; i < n; i++)
            {
                for (int j = i; j < n; j++)
                {
                    if (s[i].score < s[j].score)
                    {
                        Student t = s[i];
                        s[i] = s[j];
                        s[j] = t;
                    }
                }
            }
            for (int i = 0; i < n; i++)
                printf("%s %d\n",s[i].name, s[i].score);
            break;
        
        case 2:
            if (n >= 100) { printf("通讯录已满\n"); break; }
            scanf("%s %d", s[n].name, &s[n].score);
            n++;
            printf("添加成功\n");
        break;

        case 3:
            scanf("%s", target);
            found = 0;
            for (int i = 0; i < n; i++)
            {
                if (strcmp(s[i].name,target) == 0)
                {
                    Student *p1 = s + i;
                    Student *p2 = s + i + 1;
                    while (*p2->name != '\0')
                    {
                        *p1 = *p2;
                        p1++;
                        p2++;
                    }
                    found = 1;
                    break;
                }
            }
            if (found) n--;
            if (!found) printf("未找到\n");
        break;

        case 4:
            scanf("%s", target);
            found = 0;
            for (int i = 0; i < n; i++)
            {
                if (strcmp(s[i].name,target) == 0)
                {
                    printf("%s %d\n", s[i].name, s[i].score);
                    found++;
                }    
            }
            if (!found) printf("未找到\n");
        break;
        }
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            if (s[i].score < s[j].score)
            {
                Student t = s[i];
                s[i] = s[j];
                s[j] = t;
            }
        }
    }

    fp = fopen("contacts.txt", "w");
    if (fp == NULL) { printf("open fail\n"); return 0; }

    for (int i = 0; i < n; i++)
        fprintf(fp, "%s %d\n",s[i].name, s[i].score);

    fclose(fp);
    
    return 0;
 }