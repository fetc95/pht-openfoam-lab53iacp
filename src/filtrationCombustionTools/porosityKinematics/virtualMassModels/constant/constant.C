#include "constant.H"
#include "addToRunTimeSelectionTable.H"
#include "fvc.H"

namespace Foam
{
namespace virtualMassModels
{
    defineTypeNameAndDebug(constant, 0);
    addToRunTimeSelectionTable
    (
        virtualMassModel,
        constant,
        dictionary
    );
}
}

Foam::virtualMassModels::constant::constant(const dictionary& dict, const porosityKinematics& pK)
:
    virtualMassModel(dict, pK),
    value_("value", dimensionSet(1, -3, 0, 0, 0, 0, 0), dict.get<scalar>("value"))
{}

Foam::tmp<Foam::volVectorField>
Foam::virtualMassModels::constant::VM(const volScalarField& rho, const volVectorField& U) const
{
    // VM = value * (dU/dt + (U·∇)U)
    // Returns vector field [kg/(m^2 s^2)] = [N/m^3]
    return value_ * (fvc::ddt(U) + (U & fvc::grad(U)));
}

bool 
Foam::virtualMassModels::constant::read(const dictionary& dict)
{
    value_ = dimensionedScalar("value", dimensionSet(1, -3, 0, 0, 0, 0, 0), dict.get<scalar>("value"));
    return true;
}
