# PHT OpenFOAM Lab53 IACP FEB RAS

OpenFOAM solvers for simulating heat transfer processes in porous media (porous heat transfer, PHT)

## Overview

In project **PHT OpenFOAM Lab53 IACP FEB RAS**, we develop the OpenFOAM solvers and libraries to simulate the transient fluid flow and heat transfer in porous media. The solvers are developed in the Laboratory of Fluid Mechanics of [Institute of Automation and Control Processes FEB RAS](https://iacp.dvo.ru/) and (earlier) [Far Eastern Federal University](https://dvfu.ru/).

**phtEnthalpyFoam** — fluid flow in porous media without phase changes and chemical reactions. This solver allows one to simulate flows through the "inert" porous materials like rocks, metallic balls, etc. as in sensible heat thermal energy storage or flow through the self-heating porous media.

**porousHeatTransferFoam** — fluid flow in porous media. Optional modeling of phase transitions in the condenced phase like granular PCM. This solver allows one to model flows in packed bed thermal energy storages with phase changes.

**phtMetalExtractionFoam** — gas flow through a four-component reacting solid porous phase consisting of an inert, a combustible, a melting/evaporating component and an optional solid combustion product. Evaporation condensation modeling is in the test mode.

**phtGasificationFoam** — gas flow through solid porous material which is gasified in accordance with Arrhenius law. The material can consist of multiple gasifiable components, and the transport of gasification products is included.

## Description

The solvers were developed on [OpenFOAM from OpenCFD](www.openfoam.com) and tested for version v2412. Please do the following steps to compile:

1. Download ZIP this project from Github and, through the prompt, move it to your $HOME/OpenFOAM Ubuntu directory.
2. Unzip the archive by running "unzip pht-openfoam-lab53iacp-master.zip" and run "mv pht-openfoam-lab53iacp-master OpenFOAM-PHT53IACP" in the prompt.
3. Run "echo 'source $HOME/OpenFOAM/OpenFOAM-PHT53IACP/etc/bashrc' >> ~/.bashrc" in the prompt.
4. Run ". $HOME/.bashrc" in the prompt.
5. Change directory to OpenFOAM-PHT53IACP and run ./Allwmake script.

### Running features
Solvers **phtGasificationFoam** and **phtMetalExtractionFoam** use a template based on porosity (gas volume fraction), ***true*** density and ***true*** velocity of the gas when calculating the gas dynamics, but the gas face flux `phi` actually represents Porosity\*Density\*Velocity. So, there is a question can arise how to use such OpenFOAM constraints as `flowRate[Inlet/Outlet]Velocity` and `fluxCorrectedVelocity` which do not use volume fraction field, but use `phi` which includes the volume fraction. Here is the brief instruction. When you need to set a volumetric flow rate using flow rate condition, choose `massFlowRate` mode, but type `Porosity` as `rho` field in the condition interface. 

Example: 
```
type            flowRateInletVelocity;
rho             Porosity;
massFlowRate    0.1;
value           (0 0 0);
```

When you need to set mass flow rate (integral of Porosity\*Density\*Velocity), use `rhoEff` (`rhoEff.fluid` in phtGasificationFoam) as `rho`.

Example:
```
type            flowRateInletVelocity;
rho             rhoEff;
massFlowRate    0.1;
value           (0 0 0);
```

When using `fluxCorrectedVelocity` boundary condition, it is mandatory to type `rhoEff` or `rhoEff.fluid` as `rho`. Otherwise the velocity value at the patch will not be calculated correctly.

```
type         fluxCorrectedVelocity;
rho          rhoEff.fluid;
```

## Usage

The project **PHT OpenFOAM Lab53 IACP FEB RAS** is released under [Creative Commons Attribution-NonCommercial 4.0 International Public License](https://creativecommons.org/licenses/by-nc/4.0/legalcode) (see file LICENSE in the main directory or www.creativecommons.org/licenses/by-nc/4.0/legalcode). The project **PHT OpenFOAM Lab53 IACP FEB RAS** is released in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. Please feel free to extend, modify and use our solvers and libraries according to your requirement, but only for non-commerical usage. When using this project, please cite the project as follows:

For solver **phtEnthalpyFoam**, cite work \[1].

For solver **porousHeatTransferFoam**, cite work \[2].

For solver **phtGasificationFoam**, cite work \[3].

For solver **phtMetalExtractionFoam**, cite work \[4].

## References

1. N. A. Lutsenko, S. S. Fetsov, K. G. Borovik, A. S. Kim. Gas flow and heat transfer in granular energy-releasing materials:
   Novel computational model and important features // Int J Heat Mass Transf. 2022. V. 199, Article 123464. https://doi.org/10.1016/j.ijheatmasstransfer.2022.123464
2. S. S. Fetsov, N. A. Lutsenko. A novel computational model and OpenFOAM solver for simulating thermal energy storages based on granular phase change materials: 
Advantages and applicability // J Energy Storage. 2023. V. 65. Article 107294. https://doi.org/10.1016/j.est.2023.107294
3. Lutsenko N. A., Borovik K. G. Gasification of solid fuels in low-temperature gas generator: a new computational model and a study of the effect 
of gasifier length // Int J Heat Mass Transf. 2024. V. 231. Article 125876. https://doi.org/10.1016/j.ijheatmasstransfer.2024.125876
4. Fetsov S. S., Lutsenko N. A., Borovik K. G. Effect of phase transitions on combustion of porous carbon-containing media 
with melting metal impurities // Int J Multiph Flow. 2026.V. 202. Article 105824. https://doi.org/10.1016/j.ijmultiphaseflow.2026.105824
