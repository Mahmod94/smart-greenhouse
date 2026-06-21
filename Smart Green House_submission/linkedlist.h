typedef struct LinkedList {
  
  int temp;
  
  int second,minute,hour,day,month,year;
  
  struct LinkedList *next;

} 
LinkedList;

void insertFirst(struct LinkedList **first, LinkedList *el);



int isMember(struct LinkedList **first, LinkedList *el);



void removelast(LinkedList **first);




void removeEl(struct LinkedList **first, LinkedList *el);



LinkedList *readSensor(int y,int m,int d, int h, int min, int t,LinkedList **a);


void printList(LinkedList *first);



LinkedList* selectionSort(struct LinkedList* first);



void Empty(struct LinkedList *first);