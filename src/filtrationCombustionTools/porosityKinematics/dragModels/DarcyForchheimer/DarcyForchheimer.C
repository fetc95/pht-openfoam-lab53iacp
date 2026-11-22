#include "DarcyForchheimer.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
namespace dragModels
{
    defineTypeNameAndDebug(DarcyForchheimer, 0);
    addToRunTimeSelectionTable
    (
        dragModel,
        DarcyForchheimer,
        dictionary
    );
}
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::dragModels::DarcyForchheimer::DarcyForchheimer
(
    const dictionary& dict,
    const porosityKinematics& pK
)
:
    dragModel(dict, pK),
    linear_
    (
        "linear",
        dimensionSet(0, -2, 0, 0, 0, 0, 0),  // [1/m^2]
        dict.get<scalar>("linear")
    ),
    inertial_
    (
        "inertial",
        dimensionSet(0, -1, 0, 0, 0, 0, 0),  // [1/m]
        dict.get<scalar>("inertial")
    )
{
    Info<< "    Using Darcy-Forchheimer drag model:" << endl
        << "        linear coefficient: " << linear_.value() << " 1/m^2" << endl
        << "        inertial coefficient: " << inertial_.value() << " 1/m" 
        << endl;
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::tmp<Foam::volScalarField>
Foam::dragModels::DarcyForchheimer::KD() const
{
    return tmp<volScalarField>::New
    (
        IOobject
        (
            "KD",
            mesh_.time().timeName(),
            mesh_,
            IOobject::NO_READ,
            IOobject::NO_WRITE,
            IOobject::NO_REGISTER
        ),
        mesh_,
        linear_
    );
}


Foam::tmp<Foam::volScalarField>
Foam::dragModels::DarcyForchheimer::KD2() const
{
    return tmp<volScalarField>::New
    (
        IOobject
        (
            "KD2",
            mesh_.time().timeName(),
            mesh_,
            IOobject::NO_READ,
            IOobject::NO_WRITE,
            IOobject::NO_REGISTER
        ),
        mesh_,
        inertial_
    );
}


bool Foam::dragModels::DarcyForchheimer::read
(
    const dictionary& dict
)
{
    dragModel::read(dict);
    
    linear_ = dimensionedScalar
    (
        "linear",
        dimensionSet(0, -2, 0, 0, 0, 0, 0),
        dict.get<scalar>("linear")
    );
    
    inertial_ = dimensionedScalar
    (
        "inertial",
        dimensionSet(0, -1, 0, 0, 0, 0, 0),
        dict.get<scalar>("inertial")
    );
    
    return true;
}


// ************************************************************************* //
