#include "CobleKingery.H"
#include "addToRunTimeSelectionTable.H"

namespace Foam
{
namespace relativeThermalConductivityModels
{
    defineTypeNameAndDebug(CobleKingery, 0);
    addToRunTimeSelectionTable
    (
        relativeThermalConductivityModel,
        CobleKingery,
        dictionary
    );
}

Foam::relativeThermalConductivityModels::CobleKingery::CobleKingery(const dictionary& dict, const porosityKinematics& pK)
:
    relativeThermalConductivityModel(dict, pK)
{
    Info<< "    Using Coble-Kingery relative thermal conductivity model" << endl;
}

tmp<volScalarField> 
Foam::relativeThermalConductivityModels::CobleKingery::relativeKappa() const
{
    // relativeKappa = 1 - 1.5*Porosity + 0.5*Porosity*Porosity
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
        1.0 - (1.5 - 0.5*Porosity_)*Porosity_
    );
}

bool Foam::relativeThermalConductivityModels::CobleKingery::read(const dictionary& dict) { return true; }
}
