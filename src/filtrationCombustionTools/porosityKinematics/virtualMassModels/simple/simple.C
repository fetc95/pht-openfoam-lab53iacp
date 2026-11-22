#include "simple.H"
#include "addToRunTimeSelectionTable.H"
#include "fvc.H"

namespace Foam
{
namespace virtualMassModels
{
    defineTypeNameAndDebug(simple, 0);
    addToRunTimeSelectionTable
    (
        virtualMassModel,
        simple,
        dictionary
    );
}
}

Foam::virtualMassModels::simple::simple(const dictionary& dict, const porosityKinematics& pK)
:
    virtualMassModel(dict, pK)
{
    Info<< "    Using simple virtual mass model" << endl;
}

Foam::tmp<Foam::volVectorField>
Foam::virtualMassModels::simple::VM(const volScalarField& rho, const volVectorField& U) const
{
    // VM = rho * (dU/dt + (U·∇)U)
    // Returns vector field [kg/(m^2 s^2)] = [N/m^3]
    return Porosity_ * rho * (fvc::ddt(U) + (U & fvc::grad(U)));
}

bool Foam::virtualMassModels::simple::read(const dictionary& dict)
{
    return true;
}
