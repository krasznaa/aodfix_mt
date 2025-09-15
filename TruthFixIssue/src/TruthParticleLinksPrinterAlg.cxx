// Copyright (C) 2002-2025 CERN for the benefit of the ATLAS collaboration

// Local include(s).
#include "TruthParticleLinkPrinterAlg.h"

// Framework include(s).
#include "StoreGate/ReadHandle.h"

namespace xAODPrinter
{

   StatusCode TruthParticleLinkPrinterAlg::initialize()
   {
      // Initialize the handle key(s).
      ATH_CHECK(m_key.initialize());

      // Return gracefully.
      return StatusCode::SUCCESS;
   }

   StatusCode TruthParticleLinkPrinterAlg::execute(const EventContext &ctx) const
   {
      // Retrieve the truth particle container.
      auto particles = SG::makeHandle(m_key, ctx);

      // Print a header.
      ATH_MSG_INFO("Container: " << m_key.key());

      // Accessor(s).
      static const SG::AuxElement::ConstAccessor<std::vector<ElementLink<xAOD::TruthParticleContainer>>>
          acc_parentLinks("parentLinks");
      static const SG::AuxElement::ConstAccessor<std::vector<ElementLink<xAOD::TruthParticleContainer>>>
          acc_childLinks("childLinks");

      // Loop over the particles in the container.
      for (std::size_t index = 0; const xAOD::TruthParticle *particle : *particles)
      {
         ATH_MSG_INFO("  - Particle " << index++);
         // Print the links to its parent(s).
         const auto &parentLinks = acc_parentLinks(*particle);
         for (std::size_t pindex = 0; const auto &parentLink : parentLinks)
         {
            ATH_MSG_INFO("    * Parent " << pindex++ << ": " << parentLink.dataID() << " [" << parentLink.index() << "]");
         }
         // Print the links to its child(ren).
         const auto &childLinks = acc_childLinks(*particle);
         for (std::size_t cindex = 0; const auto &childLink : childLinks)
         {
            ATH_MSG_INFO("    * Child " << cindex++ << ": " << childLink.dataID() << " [" << childLink.index() << "]");
         }
      }

      // Return gracefully.
      return StatusCode::SUCCESS;
   }

} // namespace xAODPrinter
