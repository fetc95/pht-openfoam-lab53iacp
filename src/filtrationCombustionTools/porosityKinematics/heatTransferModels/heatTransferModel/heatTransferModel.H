#ifndef heatTransferModel_H
#define heatTransferModel_H

#include "volFields.H"
#include "dictionary.H"
#include "runTimeSelectionTables.H"
#include "fvMesh.H"

namespace Foam
{

// Forward declaration
class porosityKinematics;

/*---------------------------------------------------------------------------*\
                       Class heatTransferModel Declaration
\*---------------------------------------------------------------------------*/

class heatTransferModel
{
protected:

    // Protected Data

        //- Reference to porosity kinematics
        const porosityKinematics& pK_;

        //- Reference to mesh
        const fvMesh& mesh_;

        //- Reference to porosity field
        const volScalarField& Porosity_;


public:

    //- Runtime type information
    TypeName("heatTransferModel");


    // Declare runtime constructor selection table

        declareRunTimeSelectionTable
        (
            autoPtr,
            heatTransferModel,
            dictionary,
            (
                const dictionary& dict,
                const porosityKinematics& pK
            ),
            (dict, pK)
        );


    // Constructors

        //- Construct from dictionary and porosity kinematics
        heatTransferModel
        (
            const dictionary& dict,
            const porosityKinematics& pK
        );

        //- Destructor
        virtual ~heatTransferModel() = default;


    // Selectors

        //- Select constructed from dictionary and porosity kinematics
        static autoPtr<heatTransferModel> New
        (
            const dictionary& dict,
            const porosityKinematics& pK
        );


    // Member Functions

        //- Return heat transfer coefficient [W/(m^3 K)]
        virtual tmp<volScalarField> KH() const = 0;

        //- Read model coefficients if changed
        virtual bool read(const dictionary& dict);
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif
