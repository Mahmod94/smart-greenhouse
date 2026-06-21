#include "Records.h"


float sum = 0;
float sizeOfList = 0;

void readSensor(Records **first,float temper, DateTime date1)
{

    Records *newTemperature =  malloc(sizeof(Records));
    if(newTemperature == NULL)
    {
      newTemperature = *first;
      while (newTemperature->next != NULL)
      {newTemperature = newTemperature->next;}
      removeElement(first, newTemperature);
      newTemperature = malloc(sizeof(Records));
      
    }
    newTemperature->temperature = temper;
    newTemperature->timeStamp = date1;

    insertLast(first, newTemperature);
}
int listSize(Records *first)
{
    int count = 0;
    Records *current = first;
    while(current != NULL)
    {
        count++;
        current = current->next;
    }
    return count;
}
void insertLast(Records **first, Records *newTemp)
{
    static const int SevenDaysRecords = 10080;

    if(*first == NULL)
    {
        *first = newTemp;
        (*first)->next = NULL;
        return;
    }
    Records *temp = *first;
    while(temp->next != NULL)
    {
        temp = temp->next;
    }
        temp->next = newTemp;
        temp->next->next = NULL;
    sum += temp->temperature;
    sizeOfList += 1;

}

void removeFirst(Records **first)
{
    
  if (first == NULL || *first == NULL) {
       
  printf("List is empty, nothing to remove.\n");
        
  return;
    }
    
  Records *temp = *first;
    
  *first = (*first)->next;
    
free(temp);

}


void calculateDailyaverageTemperature(Records *first, DateTime time_stamp, Records **min, Records **max, float *aver)
{
 int sum1;   
  if(first == NULL)
    
        return;
    
  volatile uint32_t count = 0;
   
  Records *curr = first;
  
  if(min == NULL || *min==NULL) {*min = first;}
  if (max == NULL || *max == NULL){*max = first;} 
    
  if((*max)->timeStamp.days != curr->timeStamp.days){*max = curr;}
    
  if((*max)->timeStamp.days != curr->timeStamp.days){ *min = curr;}
    
  
    
   
  while (curr != NULL)
    {
     
    if(isSameDate(curr->timeStamp, time_stamp))
  
    {
            sum1 += curr->temperature;
   
    count++;
            if(curr->temperature > (*max)->temperature)
                *max = curr;
            if(curr->temperature < (*min)->temperature)
                *min = curr;
        }
        
curr = curr->next;
    }
    
if(count == 0)
        return;
    
*aver = sum1 / count;
}



bool isSameDate(DateTime a, DateTime b)
{
    return a.days == b.days && a.months == b.months && a.years == b.years;
}

void printRecords(Records *first)
{
    if (first == NULL)
    {
        printf("Error from printList: your list is empty!\n");
        return;
    }
    Records *tmp = first;
    for (Records *tmp = first; tmp != NULL; tmp = tmp->next) 
    {
        printf("Temperature: %2f\tTime Stamp:    %d:%d:%d\n", tmp->temperature, tmp->timeStamp.hours, tmp->timeStamp.minutes, tmp->timeStamp.seconds);
    }
}

bool isMember(Records **first,Records *el)

{
    bool isM = false;
    
Records *temp = *first;
    
while (temp != NULL)
    {
        
  if (temp == el)
        
  { return true;}
        
  temp = temp->next;
    }
    
return isM;
}

void removeElement(Records **first , Records *el)
{
  if (first == NULL || el == NULL)
    
    { return;}
 
  if(isMember(first, el) == 0)
    {return ;}
  Records *tmp = *first;
    
  Records *prev = NULL;
    while(tmp != NULL)
    {
        if (tmp != el){
        prev = tmp;
        tmp = tmp->next;
        continue;
        }
        if(prev == NULL)
        {
            tmp = tmp->next;
            (*first) = tmp;
            return;
        }
        else if(tmp->next == NULL)
        {
            prev->next = NULL;
            
    free(tmp);
            return;
        }
        else{
            prev->next = tmp->next;
            
    free(tmp);
            return;
        }
    
    }
}

void clearMemory(Records ** first)
{
   
  if (first == NULL || *first == NULL){ return;}
   
  Records *curr = *first;
    
  Records *nextNode = NULL;
    
  while (curr !=NULL)
    {
        
    nextNode = curr->next;
       
    free(curr);
       
    curr = nextNode;
    }
   
  *first = NULL;
  sum = 0;
  sizeOfList= 0;
}



float Aver(Records* first)
{
  return (sum / sizeOfList);
}
