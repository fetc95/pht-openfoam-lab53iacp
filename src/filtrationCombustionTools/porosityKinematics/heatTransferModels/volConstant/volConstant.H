#ifndef volConstantHeatTransfer_H
#define volConstantHeatTransfer_H

#include "heatTransferModel.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace heatTransferModels
{

/*---------------------------------------------------------------------------*\
                         Class volConstant Declaration
\*---------------------------------------------------------------------------*/

class volConstant
:
    public heatTransferModel
{
    // Private Data

        //- Constant volumetric heat transfer coefficient [W/(m^3 K)]
        dimensionedScalar value_;


public:

    //- Runtime type information
    TypeName("volConstant");


    // Constructors

        //- Construct from dictionary and porosity kinematics
        volConstant
        (
            const dictionary& dict,
            const porosityKinematics& pK
        );


    //- Destructor
    virtual ~volConstant() = default;


    // Member Functions

        //- Return heat transfer coefficient [W/(m^3 K)]
        virtual tmp<volScalarField> KH() const override;

        //- Read model coefficients if changed
        virtual bool read(const dictionary& dict);
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace heatTransferModels
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif
