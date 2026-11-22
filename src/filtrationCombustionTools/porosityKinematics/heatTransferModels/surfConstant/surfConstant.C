#include "surfConstant.H"
#include "addToRunTimeSelectionTable.H"

namespace Foam
{
namespace heatTransferModels
{
    defineTypeNameAndDebug(surfConstant, 0);
    addToRunTimeSelectionTable(heatTransferModel, surfConstant, dictionary);
}

Foam::heatTransferModels::surfConstant::surfConstant(const dictionary& dict, const porosityKinematics& pK)
:
    heatTransferModel(dict, pK),
    value_("value", dimEnergy/dimTime/dimArea/dimTemperature, dict.get<scalar>("value")),
    d_("d", dimLength, dict.get<scalar>("d")),
    coeff_(dict.getOrDefault<scalar>("coeff", 6.0))
{}

tmp<volScalarField> 
Foam::heatTransferModels::surfConstant::KH() const
{
    return tmp<volScalarField>::New
    (
        IOobject
        (
            "KH",
            mesh_.time().timeName(),
            mesh_
        ),
        coeff_*(1.0 - Porosity_)/d_ * value_
    );
}

bool Foam::heatTransferModels::surfConstant::read(const dictionary& dict)
{
    value_ = dimensionedScalar("value", dimensionSet(1, 0, -3, 1, 0, 0, 0), dict.get<scalar>("value"));
    d_ = dimensionedScalar("d", dimLength, dict.get<scalar>("d"));
    coeff_ = dict.getOrDefault<scalar>("coeff", 6.0);
    return true;
}
}
