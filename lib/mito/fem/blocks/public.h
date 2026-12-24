// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

// code guard
#pragma once


// external packages
#include "externals.h"

// get the forward declarations
#include "forward.h"

// the blocks factories
#include "blocks.h"

// published types factories; this is the file you are looking for...
#include "api.h"

// classes implementation
#include "NodalLoadBlock.h"
#include "TimoshenkoStiffnessBlock.h"
#include "ValueGradientBlock.h"
#include "GradientGradientBlock.h"
#include "ValueValueBlock.h"
#include "ValueBlock.h"
#include "L2NormBlock.h"
#include "BlockSum.h"
#include "BlockProduct.h"

// factories implementation
#include "factories.h"

// the blocks algebra
#include "algebra.h"


// end of file
