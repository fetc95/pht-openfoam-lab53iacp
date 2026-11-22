#include "MaxwellEucken.H"
#include "addToRunTimeSelectionTable.H"

namespace Foam
{
namespace relativeThermalConductivityModels
{
    defineTypeNameAndDebug(MaxwellEucken, 0);
    addToRunTimeSelectionTable
    (
        relativeThermalConductivityModel,
        MaxwellEucken,
        dictionary
    );
}

Foam::relativeThermalConductivityModels::MaxwellEucken::MaxwellEucken(const dictionary& dict, const porosityKinematics& pK)
:
    relativeThermalConductivityModel(dict, pK)
{
    Info<< "    Using Maxwell-Eucken relative thermal conductivity model" << endl;
}

tmp<volScalarField> 
Foam::relativeThermalConductivityModels::MaxwellEucken::relativeKappa() const
{
    // relativeKappa = (1 - Porosity) / (1 + 0.5 * Porosity)
    return tmp<volScalarField>::New
    (
        IOobject
        (
            "relativeKappa",
            mesh_.time().timeName(),
            mesh_,
            IOobject::NO_READ,
            IOobject::NO_WRITE,
            IOobject::NO_REGISTER
        ),
        (1.0 - Porosity_) / (1.0 + 0.5 * Porosity_)
    );
}

bool Foam::relativeThermalConductivityModels::MaxwellEucken::read(const dictionary& dict) { return true; }
}
