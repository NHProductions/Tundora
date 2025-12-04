#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include "Tundora.h";
typedef int (*CompareFunction)(void*,void*);
typedef struct {
    char* Content;
    int length;
} string;
string VoidString(int len) {
    string s;
    s.length = len;
    s.Content = calloc(len, sizeof(char));
    return s;
}
string NewStr(char* Content) {
    char* Temp = Content;
    int length = 0;
    char *terminator = "\0";
    while (1==1) {
        if (*(Temp + length) == *terminator) {
            break;
        }
        else {
            length++;
        }
    }
    string N = VoidString(length);
    memcpy(N.Content, Content, length);
    return N;
}
void AddCharacter(string* a, char b) {
    a->Content[a->length] = b;
    a->Content = realloc(a->Content, a->length+1);
    a->length+=1;
    a->Content[a->length] = '\0';
}
void ConcatStrings(string* a, string b) {
    int OG_Length = a->length;
    a->length+=b.length;
    a->Content = realloc(a->Content,a->length+1);
    if (a->Content == NULL) {
        printf("MNString; Ln 40. Realloc failed.");
    }
    char *Terminator = '\0';
    for (int i=0;i<b.length;i++) {
        a->Content[i+OG_Length] = b.Content[i];
    }
    a->Content[a->length] = '\0';
    
}
void DestroyString(string* s) {
    if (s->Content != NULL) {
        free(s->Content);
        s->Content = NULL;
        s->length = 0;
    }
}
struct List_Node {
    void* data;
    struct List_Node* Next;
}  ;
typedef struct  {

    struct List_Node* First;
    int length;

} List;
List NewList() {
    List Toreturn;
    Toreturn.First = NULL;
    Toreturn.length = 0;
    return Toreturn;
};
struct List_Node* List_GetElement(List* L, int Index) {
    if (Index == -1) {
        // Gets last element in the list
        struct List_Node* Current_Data = L->First;
        while (Current_Data->Next != NULL) {
            Current_Data = Current_Data->Next;
        }
        return Current_Data;
    }
    else {
        // gets element at index
        struct List_Node* Current_Data = L->First;
        if (Index >= L->length) {
            printf("List Access Error!");    
            return NULL;
        }
        for (int i = 0; i < Index; i++) {
            Current_Data = Current_Data->Next;
        }
        return Current_Data;


    }
}
void List_AppendElement(List* L, void* Value) {
    // Appends element to end of array.
    struct List_Node* ToAdd = malloc(sizeof(struct List_Node));
    ToAdd->data = Value;
    ToAdd->Next = NULL;
    if (L->length == 0) {
        L->First = ToAdd;
    }
    else {
        List_GetElement(L,-1)->Next = ToAdd;
    }
    L->length++;


};
void List_InsertElement(List* L, int Index, void *Value) {
    // so here, gotta change the element before index's -> next value to the new value
    
    struct List_Node* ToAdd = malloc(sizeof(struct List_Node));
    ToAdd->data = Value;
    if (Index != 0) {
    // Index-1->next = ToAdd;
    // ToAdd->next = Index
    struct List_Node* Before = List_GetElement(L,Index-1);
    struct List_Node* After = List_GetElement(L,Index);

    Before->Next = ToAdd;
    ToAdd->Next = After;
    }
    else {
        ToAdd->Next = L->First;
        L->First = ToAdd;
    }
    L->length++;
}
void List_DeleteElement(List* L, int Index) {
    if (Index < 0 || Index >= L->length) return;

    struct List_Node* ToDelete;
    if (Index == 0) {
        ToDelete = L->First;
        L->First = ToDelete->Next;
    } else {
        struct List_Node* Before = List_GetElement(L, Index - 1);
        ToDelete = Before->Next;
        Before->Next = ToDelete->Next;
    }
    free(ToDelete);
    L->length--;
}
int CMP_int(void* AA, void* BA) {
    // If A>B; 1 | If A==B; 0 | If A<B; -1
    int A = *((int*)AA);
    int B = *((int*)BA);
    if (A==B) {
        return 0;
    }
    return ((A-B)/abs(A-B));

}
List List_FindInstances(List* L, void* Value,CompareFunction cmp) {
    // Finds instances of an element in a list, and appends them to another list.
    List Instances = NewList();
    for (int i = 0; i < L->length; i++) {
        struct List_Node* LN = List_GetElement(L,i);
        if (cmp(LN->data, Value) == 0) {
            int* ToBeAdded = malloc(sizeof(int));
            *ToBeAdded = i;
            void* PtrToAdded = ToBeAdded;
            List_AppendElement(&Instances, PtrToAdded);
        }
    }
    return Instances;
}
enum PRINT_LIST_SPECIFIERS {
    INT=1
};
void List_Print(List* L, int Case) {
    for (int i = 0; i < L->length;i++) {
        switch (Case) {
            case INT: {
                printf("%d\n", *((int*)List_GetElement(L,i)->data));
            }
        }
    }
}
void* List_VdP(int i) {
    int* k = malloc(sizeof(int));
    *k = i;
    return k;
}
void List_Free_List(List* L) {
    for (int i = L->length-1; i >= 0; i--) {
        struct List_Node* LN = List_GetElement(L,i);
        free(LN->data);
        free(LN);
    }
    L->First = NULL;
    L->length = 0;
}
void List_ForEach(List* L, void (*func)(void*)) {
    // takes in a list and does a function on each element.
    for (int i = 0; i < L->length; i++) {
        func(List_GetElement(L,i)->data);
    }

}
enum LINE_TYPES {
    QUEUE=0,
    STACK=1
};
typedef struct {
    int Type;
    List Entries;
} Line;
Line NewLine(int Type) {
    Line Ln;
    Ln.Entries = NewList();
    Ln.Type = Type;
    return Ln;
}
void Line_Push(Line* Ln, void* v) {
    if (Ln->Type == STACK) {
        List_InsertElement(&Ln->Entries,0,v);
    }
    else if (Ln->Type == QUEUE) {
        List_AppendElement(&Ln->Entries,v);
    }
    
}
void* Line_Pop(Line* Ln) {
    if (Ln->Entries.length == 0) {
        return NULL;
    }
    void* ToReturn;
    if (Ln->Type == STACK) {
        ToReturn = List_GetElement(&Ln->Entries,Ln->Entries.length-1)->data;
        List_DeleteElement(&Ln->Entries,Ln->Entries.length-1);
    }
    else if (Ln->Type == QUEUE)
    {
        ToReturn = List_GetElement(&Ln->Entries,0)->data;
        List_DeleteElement(&Ln->Entries,0);
    }
    return ToReturn;
}
void* Line_Peek(Line* Ln) {
    if (Ln->Type == STACK) {
        return Ln->Entries.First->data;
    }
    else if (Ln->Type == QUEUE)
    {
        return List_GetElement(&Ln->Entries, -1)->data;
    }
    return NULL;
}
typedef struct {
    void* Data;
    int Length;
    int ElementSize;
} Array;
Array NewArray(int len, int elementSize) {
    // so this allocates memory to a new array of size len
    Array A;
    A.Length = len;
    A.ElementSize = elementSize;
    A.Data = malloc(elementSize*len); // allocate memory;
    return A;
}
void Array_Set(Array* A, int index, void* value) {
    if (index < 0 || index >= A->Length) {
        printf("Out of Bounds Error\n");
        return;
    }
    void* dest = (char*)A->Data + index * A->ElementSize;  
    memcpy(dest, value, A->ElementSize);
}
void* Array_Get(Array* A, int index) {
    if (A->Length == 0 || index > A->Length) {
        printf("Out of bounds error");
        return NULL;
    }
    return (char*)A->Data + index * A->ElementSize;
}
void Array_Free(Array* A) {
    for (int i = 0; i < A->Length; i++) {
        free(A->Data);
    }
    A->Length = 0;
    A->ElementSize = 0;
}
typedef struct {
    void* Key;
    void* Value;
} Hashmap_Entry;
typedef struct {


    Array Buckets;
    int (*hash)(void* v);
    int (*comp)(void* a, void* b);
} Hashmap;

Hashmap NewMap(int Bucket_Amt, int (*hash)(void* v), int (*comp)(void* a, void* b)) {
    Hashmap HM;
    HM.Buckets = NewArray(Bucket_Amt, sizeof(List));
    for (int i = 0; i < HM.Buckets.Length; i++) {
        List* L = malloc(sizeof(List));
        *L = NewList();
        Array_Set(&HM.Buckets,i,L);
    }
    HM.hash = hash;
    HM.comp = comp;
    return HM; 
}
int strcmp(void* AA, void* BB) {
    string A = *((string*)AA);
    string B = *((string*)BB);
    if (A.length != B.length) return 1;

    for (int i = 0; i < A.length; i++) {
        if (A.Content[i] != B.Content[i]) return 1;
    }
    return 0; // equal
}
void* Map_GetKey(Hashmap* HM, void* key) {
    int index = HM->hash(key) % HM->Buckets.Length;
    void* BucketFound = Array_Get(&HM->Buckets,index);
    List *N = (List*)BucketFound;
    for (int i = 0; i < N->length; i++) {
        Hashmap_Entry* entry = (Hashmap_Entry*)List_GetElement(N, i)->data;
        if (HM->comp(entry->Key, key) == 0) {
             return entry->Value;
            }
        }
    
    return NULL;

}
void Map_SetKey(Hashmap* HM, void* key, void* value) {
    
    int index = HM->hash(key) % HM->Buckets.Length;
    void* BucketFound = Array_Get(&HM->Buckets,index);
    List *N = (List*)BucketFound;
    Hashmap_Entry ToSet = {key, value};
    bool Found = false;
    for (int i = 0; i < N->length; i++) {
        if ( ((Hashmap_Entry*)List_GetElement(N,i)->data)->Key == key) {
            ((Hashmap_Entry*)(List_GetElement(N,i)->data))->Value = value;
            Found = true;       
        }
    }
    if (!Found) {
        Hashmap_Entry* HE = malloc(sizeof(Hashmap_Entry));
        HE->Key = key;
        HE->Value = value;
        List_AppendElement(N,HE);
    }
    
}
void DeleteKey(Hashmap* HM, void* key) {
    int index = HM->hash(key) % HM->Buckets.Length;
    void* BucketFound = Array_Get(&HM->Buckets,index);
    List *N = (List*)BucketFound;

    List M = List_FindInstances(N,key,HM->comp);
    if (M.length == 0) {
        return;
    }
    else {
        int IndexToDelete = *((int*)M.First->data);
        List_DeleteElement(N, IndexToDelete);
    }

}
int BasicHash(void* s1) {
    string* s = (string*)s1;
    int base = 0;
    for (int i = 0; i < s->length; i++) {
        base += (s->Content[i]%10)*pow(10,i);
    }
    return base;
}
void Map_Free(Hashmap *HM) {
    
    Array_Free(&HM->Buckets);
    
}
int main() {
    printf("Data Testing: \n");
    
    Hashmap Map = NewMap(4,&BasicHash,&strcmp);
    string V = NewStr("Test123");
    string V1 = NewStr("Lorem");
    void* V2 = &V;
    void* V3 = &V1;
    Map_SetKey(&Map,V2,List_VdP(9));
    Map_SetKey(&Map,V3,List_VdP(22));
    void* MapKey = Map_GetKey(&Map,V2);
    return 0;
}