#include "partialUniformValueFvPatchField.H"
//#include "partialUniformValueFvPatchField.C"
#include "addToRunTimeSelectionTable.H"
#include "volFields.H"

namespace Foam
{
    makePatchTypeFieldTypedefs(partialUniformValue);
    makePatchFields(partialUniformValue);
}
