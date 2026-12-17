#ifndef STORAGE_H
#define STORAGE_H


#include "list.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>


bool saveBooks(List*);

bool loadBooks(List*);


int getNewId(void);

#endif
