#include "none.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
namespace virtualMassModels
{
    defineTypeNameAndDebug(none, 0);
    addToRunTimeSelectionTable
    (
        virtualMassModel,
        none,
        dictionary
    );
}
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::virtualMassModels::none::none
(
    const dictionary& dict,
    const porosityKinematics& pK
)
:
    virtualMassModel(dict, pK)
{
    Info<< "    No virtual mass model selected" << endl;
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::tmp<Foam::volVectorField>
Foam::virtualMassModels::none::VM
(
    const volScalarField& rho,
    const volVectorField& U
) const
{
    return tmp<volVectorField>::New
    (
        IOobject
        (
            "VM",
            mesh_.time().timeName(),
            mesh_,
            IOobject::NO_READ,
            IOobject::NO_WRITE,
            IOobject::NO_REGISTER
        ),
        mesh_,
        dimensionedVector("zero", dimensionSet(1, -2, -2, 0, 0, 0, 0), vector::zero)
    );
}


bool Foam::virtualMassModels::none::read
(
    const dictionary& dict
)
{
    virtualMassModel::read(dict);
    return true;
}


// ************************************************************************* //
