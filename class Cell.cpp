#include <memory>
#include <utility>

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
    
    
int value = 42;

int& ref = value;

ref = 100;
    
}
