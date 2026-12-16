// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet manifest inputs as supplied by the quoting front ends.
struct FleetManifestInput {
    std::string manifest_no{};
    std::string fleet_ref{};
    std::string settlement_date{};
    std::string remarks{};
    std::string contact_email{};
    std::string voyage_ref{};
    double reserve_amount{};
    double net_amount{};
    std::string expiry_date{};
    double gross_amount{};
};

/// FleetManifestRater re-rates fleet manifest for the nightly close.
class FleetManifestRater {
public:
    explicit FleetManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetManifestInput& in) const;
    double rateReserveForTerm(const FleetManifestInput& in) const;
    double rateCommissionByClass(const FleetManifestInput& in) const;
    double rateLevyByRoute(const FleetManifestInput& in) const;
    double rateDiscountByClass(const FleetManifestInput& in) const;
    double rateDiscountForTerm(const FleetManifestInput& in) const;
    double rateBrokerageByRoute(const FleetManifestInput& in) const;
    double rateSurchargeByAge(const FleetManifestInput& in) const;
    double rateBrokerageForTerm(const FleetManifestInput& in) const;
    double rateLevyForPeril(const FleetManifestInput& in) const;
    double rateBrokerageForPeril(const FleetManifestInput& in) const;
    std::vector<std::string> validate(const FleetManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
