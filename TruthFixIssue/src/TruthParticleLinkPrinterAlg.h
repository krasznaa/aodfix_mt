// Copyright (C) 2002-2025 CERN for the benefit of the ATLAS collaboration
#ifndef TRUTHFIXISSUE_TRUTHPARTICLELINKPRINTERALG_H
#define TRUTHFIXISSUE_TRUTHPARTICLELINKPRINTERALG_H

// Framework include(s).
#include "AthenaBaseComps/AthReentrantAlgorithm.h"
#include "StoreGate/ReadHandleKey.h"

// EDM include(s).
#include "xAODTruth/TruthParticleContainer.h"

namespace xAODPrinter
{

   /// Algorithm used to demonstrate an unexpected hebaviour of AODFix
   class TruthParticleLinkPrinterAlg : public AthReentrantAlgorithm
   {
   public:
      // Inherit the base class's constructor(s).
      using AthReentrantAlgorithm::AthReentrantAlgorithm;

      /// @name Function(s) inherited from @c AthReentrantAlgorithm
      /// @{

      /// Function initialising the algorithm
      StatusCode initialize() override;
      /// Function executing the algorithm
      StatusCode execute(const EventContext &ctx) const override;

      /// @}

   private:
      /// @name Property(ies)
      /// @{

      SG::ReadHandleKey<xAOD::TruthParticleContainer> m_key{
          this,
          "Container",
          "TruthParticles",
          "Name of the input truth particle container"};

      /// @}

   }; // class TruthParticleLinkPrinterAlg

} // namespace xAODPrinter

#endif // TRUTHFIXISSUE_TRUTHPARTICLELINKPRINTERALG_H
