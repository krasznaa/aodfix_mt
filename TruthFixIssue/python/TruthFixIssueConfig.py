# Copyright (C) 2002-2025 CERN for the benefit of the ATLAS collaboration

# Core import(s).
from AthenaConfiguration.ComponentAccumulator import ComponentAccumulator
from AthenaConfiguration.ComponentFactory import CompFactory


def TruthParticleLinkPrinterAlgCfg(flags, name="TruthParticleLinkPrinter",
                                   **kwargs):
    '''Configure the TruthParticlePrinterAlg algorithm.
    '''
    # Create an accumulator to hold the configuration.
    result = ComponentAccumulator()
    # Create the algorithm.
    alg = CompFactory.xAODPrinter.TruthParticleLinkPrinterAlg(name, **kwargs)
    result.addEventAlgo(alg)
    # Return the result to the caller.
    return result
