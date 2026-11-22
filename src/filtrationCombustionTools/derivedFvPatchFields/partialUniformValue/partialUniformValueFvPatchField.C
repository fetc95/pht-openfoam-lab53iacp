#include "partialUniformValueFvPatchField.H"
//#include "addToRunTimeSelectionTable.H"

namespace Foam
{

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

template<class Type>
partialUniformValueFvPatchField<Type>::partialUniformValueFvPatchField
(
    const fvPatch& p,
    const DimensionedField<Type, volMesh>& iF
)
:
    uniformFixedValueFvPatchField<Type>(p, iF),
    aName_("none"),
    uValue_(nullptr)
{}

template<class Type>
partialUniformValueFvPatchField<Type>::partialUniformValueFvPatchField
(
    const fvPatch& p,
    const DimensionedField<Type, volMesh>& iF,
    const dictionary& dict
)
:
    uniformFixedValueFvPatchField<Type>(p, iF, dict),
    aName_(dict.lookup("a")),
    uValue_(PatchFunction1<Type>::New(p.patch(), "uniformValue", dict))
{
    // Оцениваем сразу после чтения, чтобы поле было корректным
    this->evaluate();
}

template<class Type>
partialUniformValueFvPatchField<Type>::partialUniformValueFvPatchField
(
    const partialUniformValueFvPatchField<Type>& ptf,
    const fvPatch& p,
    const DimensionedField<Type, volMesh>& iF,
    const fvPatchFieldMapper& mapper
)
:
    uniformFixedValueFvPatchField<Type>(ptf, p, iF, mapper),
    aName_(ptf.aName_), 
    uValue_(ptf.uValue_.clone(p.patch()))
{
    this->map(ptf, mapper);
}

template<class Type>
partialUniformValueFvPatchField<Type>::partialUniformValueFvPatchField
(
    const partialUniformValueFvPatchField<Type>& ptf
)
:
    uniformFixedValueFvPatchField<Type>(ptf),
    aName_(ptf.aName_),
    uValue_(ptf.uValue_.clone(this->patch().patch()))
{}

template<class Type>
partialUniformValueFvPatchField<Type>::partialUniformValueFvPatchField
(
    const partialUniformValueFvPatchField<Type>& ptf,
    const DimensionedField<Type, volMesh>& iF
)
:
    uniformFixedValueFvPatchField<Type>(ptf, iF),
    aName_(ptf.aName_),
    uValue_(ptf.uValue_.clone(this->patch().patch()))
{}

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class Type>
void partialUniformValueFvPatchField<Type>::updateCoeffs()
{
    if (this->updated())
    {
        return;
    }

    // 1. Получаем "сырое" значение u = a * v (как в uniformFixedValue)
    const scalar t = this->db().time().timeOutputValue();
//    const Type u = uValue_->value(t);

    // 2. Находим поле-множитель a на данном патче
    const volScalarField& aField =
        this->db().template lookupObject<volScalarField>(aName_);

    const scalarField& a = aField.boundaryField()[this->patch().index()];

    // 3. Восстанавливаем v = u / a
    Field<Type> v(uValue_->value(t) / max(a, SMALL));

    // 4. Присваиваем результат
    fvPatchField<Type>::operator==(v);

    fixedValueFvPatchField<Type>::updateCoeffs();
}

template<class Type>
void partialUniformValueFvPatchField<Type>::write(Ostream& os) const
{
    uniformFixedValueFvPatchField<Type>::write(os);
    os.writeKeyword("a") << aName_ << token::END_STATEMENT << nl;
}

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

//makePatchFields(partialUniformValue);

} // End namespace Foam
