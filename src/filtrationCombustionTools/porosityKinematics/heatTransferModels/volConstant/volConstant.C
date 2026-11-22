#include "volConstant.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
namespace heatTransferModels
{
    defineTypeNameAndDebug(volConstant, 0);
    addToRunTimeSelectionTable
    (
        heatTransferModel,
        volConstant,
        dictionary
    );
}
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::heatTransferModels::volConstant::volConstant
(
    const dictionary& dict,
    const porosityKinematics& pK
)
:
    heatTransferModel(dict, pK),
    value_
    (
        "value",
        dimEnergy/dimTime/dimVolume/dimTemperature,//dimensionSet(1, -3, -3, 1, 0, 0, 0),  // [W/(m^3 K)]
        dict.get<scalar>("value")
    )
{
    Info<< "    Using constant volumetric heat transfer coefficient: "
        << value_.value() << " W/(m^3 K)" << endl;
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::tmp<Foam::volScalarField>
Foam::heatTransferModels::volConstant::KH() const
{
    return tmp<volScalarField>::New
    (
        IOobject
        (
            "KH",
            mesh_.time().timeName(),
            mesh_,
            IOobject::NO_READ,
            IOobject::NO_WRITE,
            IOobject::NO_REGISTER
        ),
        mesh_,
        value_
    );
}


bool Foam::heatTransferModels::volConstant::read
(
    const dictionary& dict
)
{
    heatTransferModel::read(dict);
    value_ = dimensionedScalar
    (
        "value",
        dimensionSet(1, -3, -3, 1, 0, 0, 0),
        dict.get<scalar>("value")
    );
    return true;
}


// ************************************************************************* //
