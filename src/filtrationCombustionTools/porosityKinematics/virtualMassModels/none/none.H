#ifndef noneVirtualMass_H
#define noneVirtualMass_H

#include "virtualMassModel.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace virtualMassModels
{

/*---------------------------------------------------------------------------*\
                           Class none Declaration
\*---------------------------------------------------------------------------*/

class none
:
    public virtualMassModel
{
public:

    //- Runtime type information
    TypeName("none");


    // Constructors

        //- Construct from dictionary and porosity kinematics
        none
        (
            const dictionary& dict,
            const porosityKinematics& pK
        );


    //- Destructor
    virtual ~none() = default;


    // Member Functions

        //- Compute virtual mass coefficient [kg/(m^3)]
        virtual tmp<volVectorField> VM
        (
            const volScalarField& rho,
            const volVectorField& U
        ) const override;

        //- Read model coefficients if changed
        virtual bool read(const dictionary& dict);
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace virtualMassModels
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif
