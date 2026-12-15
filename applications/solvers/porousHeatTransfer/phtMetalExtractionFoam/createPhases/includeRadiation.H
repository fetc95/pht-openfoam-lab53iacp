Info<< "Reading radiation properties\n" << endl;

IOdictionary radiationProperties
(
    IOobject
    (
        "radiationProperties",
        runTime.constant(),
        mesh,
        IOobject::MUST_READ_IF_MODIFIED,
        IOobject::NO_WRITE
    )
);

dimensionedScalar dPore("d",dimLength,radiationProperties);
dimensionedScalar sigmaDPore = 16.*constant::physicoChemical::sigma*dPore/3.;

//Info<< constant::physicoChemical::sigma << endl;
