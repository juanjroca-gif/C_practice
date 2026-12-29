#include <memory>
#include <utility>
#include <iostream>
#include <iomanip>
#include <memory>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>
class Cell
{
    public:
    Cell(): ctr(0),logit(0)
    {
        
    }
    Cell(int ctr,int logit): ctr(ctr), logit(logit)
    {

    }
    private:
    int ctr;
    int logit;

};

int main()
{


int MAX_NUMBER_OF_STACKS = 5;
int total_num_boxes = 11;
int even_num_box_pstack = (int)( total_num_boxes/MAX_NUMBER_OF_STACKS);
int a =1;
    
}
