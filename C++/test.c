#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LEN 100
#define MAX_CONTENT_LEN 1000
#define MAX_CATEGORY_LEN 50
#define INDEX_FILENAME "notes.txt"

typedef struct Note
{
    char *title;       // 笔记标题
    char *category;    // 笔记分类
    int level;         // 笔记等级
    struct Note *next; // 指向下一个笔记
} Note;

// 生成有效的文件名
void generate_filename(char *title, char *filename)
{
    strcpy(filename, title);
    for (int i = 0; filename[i]; i++)
    {
        if (filename[i] == ' ' || filename[i] == '/' || filename[i] == '\\')
        {
            filename[i] = '_';
        }
    }
    strcat(filename, ".txt");
}

// 加载笔记索引
Note *load_notes()
{
    FILE *file = fopen(INDEX_FILENAME, "r");
    if (!file)
    {
        perror("无法打开文件进行读取");
        return NULL;
    }

    Note *head = NULL;
    Note *current = NULL;

    char line[MAX_TITLE_LEN + MAX_CATEGORY_LEN + 10]; // 笔记信息可能的最大长度
    while (fgets(line, sizeof(line), file))
    {
        Note *new_note = (Note *)malloc(sizeof(Note));
        new_note->title = (char *)malloc(MAX_TITLE_LEN);
        new_note->category = (char *)malloc(MAX_CATEGORY_LEN);
        new_note->next = NULL;

        if (sscanf(line, "%[^|]|%[^|]|%d\n", new_note->title, new_note->category, &new_note->level) != 3)
        {
            free(new_note->title);
            free(new_note->category);
            free(new_note);
            continue;
        }

        if (head == NULL)
        {
            head = new_note;
            current = head;
        }
        else
        {
            current->next = new_note;
            current = new_note;
        }
    }

    fclose(file);
    return head;
}

// 保存笔记索引
void save_notes(Note *head)
{
    FILE *file = fopen(INDEX_FILENAME, "w");
    if (!file)
    {
        perror("无法打开文件进行写入");
        return;
    }

    Note *current = head;
    while (current)
    {
        fprintf(file, "%s|%s|%d\n", current->title, current->category, current->level);
        current = current->next;
    }

    fclose(file);
}

// 添加笔记
void add_note(Note **head)
{
    Note *new_note = (Note *)malloc(sizeof(Note));
    new_note->title = (char *)malloc(MAX_TITLE_LEN);
    new_note->category = (char *)malloc(MAX_CATEGORY_LEN);
    new_note->next = NULL;

    printf("请输入笔记标题: ");
    fgets(new_note->title, MAX_TITLE_LEN, stdin);
    new_note->title[strcspn(new_note->title, "\n")] = 0; // 删除标题末尾的换行符

    printf("请输入笔记内容: ");
    char content[MAX_CONTENT_LEN];
    fgets(content, MAX_CONTENT_LEN, stdin);
    content[strcspn(content, "\n")] = 0; // 删除内容末尾的换行符

    printf("请输入笔记分类: ");
    fgets(new_note->category, MAX_CATEGORY_LEN, stdin);
    new_note->category[strcspn(new_note->category, "\n")] = 0; // 删除分类末尾的换行符

    printf("请输入笔记等级: ");
    scanf("%d", &new_note->level);
    while (getchar() != '\n')
        ; // 清除输入缓冲区中的多余字符

    if (*head == NULL)
    {
        *head = new_note;
    }
    else
    {
        Note *current = *head;
        while (current->next)
        {
            current = current->next;
        }
        current->next = new_note;
    }

    // 生成文件名并保存内容
    char filename[MAX_TITLE_LEN + 4];
    generate_filename(new_note->title, filename);
    FILE *file = fopen(filename, "w");
    if (!file)
    {
        perror("无法创建笔记文件");
        return;
    }
    fprintf(file, "%s", content);
    fclose(file);

    printf("笔记添加成功。\n");
}

// 显示所有笔记
void show_all_notes(Note *head)
{
    Note *current = head;
    int index = 1;
    printf("---------------------------------------------------------\n");
    printf("笔记\t|\t标题\t|\t分类\t|\t等级\t|\t\n");
    printf("--------|---------------|---------------|---------------|\n");
    while (current != NULL)
    {
        printf("%d\t|\t%s\t|\t%s\t|\t%d\t|\t\n", index++, current->title, current->category, current->level);
        printf("--------|---------------|---------------|---------------|\n");
        current = current->next;
    }
}

// 打开笔记
void open_note(Note *head, const char *title)
{
    Note *current = head;
    char filename[MAX_TITLE_LEN + 4];
    generate_filename((char *)title, filename);

    while (current)
    {
        if (strcmp(current->title, title) == 0)
        {
            FILE *file = fopen(filename, "r");
            if (!file)
            {
                printf("无法打开笔记文件 \"%s\"。\n", filename);
                return;
            }

            printf("标题: %s\n", current->title);
            printf("分类: %s\n", current->category);
            printf("等级: %d\n", current->level);
            printf("内容:\n");
            char line[MAX_CONTENT_LEN];
            while (fgets(line, sizeof(line), file))
            {
                printf("%s", line);
            }
            fclose(file);
            return;
        }
        current = current->next;
    }
    printf("未找到标题为 \"%s\" 的笔记。\n", title);
}

// 按等级从低到高排序，并输出排序后的笔记内容
void sort_notes_by_level(Note **head)
{
    if (*head == NULL || (*head)->next == NULL)
    {
        printf("笔记列表为空或只有一个笔记，无需排序。\n");
        return;
    }

    Note *sorted_head = NULL;
    Note *current = *head;

    while (current != NULL)
    {
        Note *next = current->next;
        if (sorted_head == NULL || current->level < sorted_head->level)
        {
            current->next = sorted_head;
            sorted_head = current;
        }
        else
        {
            Note *temp = sorted_head;
            while (temp->next != NULL && temp->next->level < current->level)
            {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
        current = next;
    }

    // 输出排序后的笔记内容
    printf("按等级从低到高排序后的笔记内容：\n");
    current = sorted_head;
    int index = 1;
    printf("---------------------------------------------------------\n");
    printf("笔记\t|\t标题\t|\t分类\t|\t等级\t|\t\n");
    printf("--------|---------------|---------------|---------------|\n");
    while (current != NULL)
    {
        printf("%d\t|\t%s\t|\t%s\t|\t%d\t|\t\n", index++, current->title, current->category, current->level);
        printf("--------|---------------|---------------|---------------|\n");
        current = current->next;
    }

    // 更新链表头指针
    *head = sorted_head;
}

// 根据等级搜索笔记
void search_notes(Note *head, const char *keyword)
{
    Note *current = head;
    int found = 0;
    int index = 1;
    while (current)
    {
        if (strstr(current->title, keyword))
        {
            if (!found)
            {
                printf("找到笔记:\n");
                printf("---------------------------------------------------------\n");
                printf("笔记\t|\t标题\t|\t分类\t|\t等级\t|\t\n");
                printf("--------|---------------|---------------|---------------|\n");
            }
            printf("%d\t|\t%s\t|\t%s\t|\t%d\t|\t\n", index++, current->title, current->category, current->level);
            printf("--------|---------------|---------------|---------------|\n");
            found = 1;
        }
        current = current->next;
    }
    if (!found)
    {
        printf("未找到包含关键字 \"%s\" 的笔记。\n", keyword);
    }
}

// 根据分类搜索笔记
void search_category_notes(Note *head, const char *category)
{
    Note *current = head;
    int found = 0;
    int index = 1;
    while (current)
    {
        if (strcmp(current->category, category) == 0)
        {
            if (!found)
            {
                printf("找到笔记:\n");
                printf("---------------------------------------------------------\n");
                printf("笔记\t|\t标题\t|\t分类\t|\t等级\t|\t\n");
                printf("--------|---------------|---------------|---------------|\n");
            }
            printf("%d\t|\t%s\t|\t%s\t|\t%d\t|\t\n", index++, current->title, current->category, current->level);
            printf("--------|---------------|---------------|---------------|\n");
            found = 1;
        }
        current = current->next;
    }
    if (!found)
    {
        printf("未找到分类为 \"%s\" 的笔记。\n", category);
    }
}

// 释放笔记链表
void free_notes(Note *head)
{
    Note *current = head;
    while (current)
    {
        Note *next = current->next;
        free(current->title);
        free(current->category);
        free(current);
        current = next;
    }
}

// 显示菜单并返回用户选择的选项
int show_menu(const char *title, const char **options, int num_options)
{
    int choice;

    printf("%s\n", title);
    printf("===============================\n");
    for (int i = 0; i < num_options; i++)
    {
        printf("%d. %s\n", i + 1, options[i]);
    }
    printf("请输入选项: ");
    scanf("%d", &choice);
    while (getchar() != '\n')
        ; // 清除输入缓冲区中的多余字符

    if (choice < 1 || choice > num_options)
    {
        printf("无效的选项，请重新输入。\n");
        return show_menu(title, options, num_options);
    }

    return choice;
}

int main()
{
    const char *title = "笔记系统菜单";
    const char *options[] = {
        "显示所有笔记",
        "打开笔记",
        "添加笔记",
        "按等级排序",
        "搜索笔记",
        "按分类搜索",
        "保存并退出"};
    int num_options = sizeof(options) / sizeof(options[0]);

    Note *notebook = load_notes();

    int choice;
    do
    {
        choice = show_menu(title, options, num_options);
        switch (choice)
        {
        case 1:
            show_all_notes(notebook);
            break;
        case 2:
        {
            char note_title[MAX_TITLE_LEN];
            printf("请输入要打开的笔记标题: ");
            fgets(note_title, sizeof(note_title), stdin);
            note_title[strcspn(note_title, "\n")] = 0; // 删除标题末尾的换行符
            open_note(notebook, note_title);
            break;
        }
        case 3:
            add_note(&notebook);
            break;
        case 4:
            sort_notes_by_level(&notebook);
            printf("笔记已按等级排序。\n");
            break;
        case 5:
        {
            char keyword[MAX_TITLE_LEN];
            printf("请输入要搜索的关键字: ");
            fgets(keyword, sizeof(keyword), stdin);
            keyword[strcspn(keyword, "\n")] = 0; // 删除关键字末尾的换行符
            search_notes(notebook, keyword);
            break;
        }
        case 6:
        {
            char category[MAX_CATEGORY_LEN];
            printf("请输入要搜索的笔记分类: ");
            fgets(category, sizeof(category), stdin);
            category[strcspn(category, "\n")] = 0; // 删除分类末尾的换行符
            search_category_notes(notebook, category);
            break;
        }
        case 7:
        {
            save_notes(notebook);
            printf("笔记已保存并退出程序。\n");
            free_notes(notebook);
            break;
        }
        default:
            printf("请你重新输入序号");
        }
        printf("按下回车键继续");
        fflush(stdout);
        getchar();
        system("clear");
    } while (choice != 7);
    return 0;
}