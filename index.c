#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node* next;
} Node;

// crear nodo
Node* create_node(int value){
    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

// insertar al final
void insert_tail(Node** head, int value){
    Node* newNode = create_node(value);

    if(*head == NULL){
        *head = newNode;
        return;
    }

    Node* temp = *head;
    while(temp->next != NULL){
        temp = temp->next;
    }

    temp->next = newNode;
}

// imprimir lista
void print_list(Node* head){
    Node* temp = head;
    while(temp != NULL){
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// eliminar cabeza
void delete_head(Node** head){
    if(*head == NULL) return;

    Node* temp = *head;
    *head = temp->next;
    free(temp);
}

// eliminar cola
void delete_tail(Node** head){
    if(*head == NULL) return;

    if((*head)->next == NULL){
        free(*head);
        *head = NULL;
        return;
    }

    Node* temp = *head;
    while(temp->next->next != NULL){
        temp = temp->next;
    }

    free(temp->next);
    temp->next = NULL;
}

// eliminar en posicion dada
void delete_at_position(Node** head, int position){
    if(*head == NULL) return;

    if(position == 0){
        delete_head(head);
        return;
    }

    Node* temp = *head;

    for(int i = 0; i < position - 1 && temp->next != NULL; i++){
        temp = temp->next;
    }

    if(temp->next == NULL) return;

    Node* aux = temp->next;
    temp->next = aux->next;
    free(aux);
}

/* en el main decidimos agregar algunos casos de prueba al igual que incluimos
funcion de crear nodos, imprimir lista e incluso insertar nodos para poder probar las funciones solicitadas
en el enunciado, como eliminar cabeza, eliminar cola y eliminar en posicion dada
*/
int main(){

    Node* head = NULL;

    insert_tail(&head, 10);
    insert_tail(&head, 20);
    insert_tail(&head, 30);
    insert_tail(&head, 40);
    insert_tail(&head, 50);

    printf("Lista original:\n");
    print_list(head);

    delete_head(&head);
    printf("\nDespues de eliminar cabeza:\n");
    print_list(head);

    delete_tail(&head);
    printf("\nDespues de eliminar cola:\n");
    print_list(head);

    delete_at_position(&head, 1);
    printf("\nDespues de eliminar posicion 1:\n");
    print_list(head);

    return 0;
}