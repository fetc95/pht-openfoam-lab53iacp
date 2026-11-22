#ifndef DarcyForchheimerDrag_H
#define DarcyForchheimerDrag_H

#include "dragModel.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace dragModels
{

/*---------------------------------------------------------------------------*\
                      Class DarcyForchheimer Declaration
\*---------------------------------------------------------------------------*/

class DarcyForchheimer
:
    public dragModel
{
    // Private Data

        //- Linear drag coefficient [1/m^2]
        dimensionedScalar linear_;

        //- Inertial drag coefficient [1/m]
        dimensionedScalar inertial_;


public:

    //- Runtime type information
    TypeName("DarcyForchheimer");


    // Constructors

        //- Construct from dictionary and porosity kinematics
        DarcyForchheimer
        (
            const dictionary& dict,
            const porosityKinematics& pK
        );


    //- Destructor
    virtual ~DarcyForchheimer() = default;


    // Member Functions

        //- Return linear drag coefficient [1/m^2]
        virtual tmp<volScalarField> KD() const override;

        //- Return inertial drag coefficient [1/m]
        virtual tmp<volScalarField> KD2() const override;

        //- Read model coefficients if changed
        virtual bool read(const dictionary& dict);
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace dragModels
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif
