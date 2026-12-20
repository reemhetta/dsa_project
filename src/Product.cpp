// person 1 add these in Product.cpp 

bool Product::hasSize(char s) const
{

    if (sizes == "-") return false;

    for ( int i = 0; i < sizes.length(); i++){
        if ( sizes[i] == s ) return true;
    }

    return false;
}

double Product::getSizeExtra(char s) const
{
    switch (s) {

        case 'S':
            return 0;
        case 'M':
            return 15;
        case 'L':
            return 30;
        default:
            return 0;
    
    }
}

