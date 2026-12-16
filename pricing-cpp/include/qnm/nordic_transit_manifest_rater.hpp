// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit manifest inputs as supplied by the quoting front ends.
struct NordicTransitManifestInput {
    std::string manifest_no{};
    std::string transit_ref{};
    double net_amount{};
    double reserve_amount{};
    bool cancelled_flag{};
    int container_count{};
    std::string peril_code{};
    bool approved_flag{};
    bool lien_flag{};
    double deductible_amount{};
    std::string port_of_discharge{};
    int priority{};
    std::string voyage_ref{};
};

/// NordicTransitManifestRater validates nordic transit manifest when the surveyor report arrives.
class NordicTransitManifestRater {
public:
    explicit NordicTransitManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitManifestInput& in) const;
    double rateExcessByClass(const NordicTransitManifestInput& in) const;
    double rateLevyForTerm(const NordicTransitManifestInput& in) const;
    double rateReserve(const NordicTransitManifestInput& in) const;
    double rateBrokerageForTerm(const NordicTransitManifestInput& in) const;
    double rateCommissionByRoute(const NordicTransitManifestInput& in) const;
    double rateExcess(const NordicTransitManifestInput& in) const;
    double rateLevyByClass(const NordicTransitManifestInput& in) const;
    double rateExcessForPeril(const NordicTransitManifestInput& in) const;
    double rateReserveByAge(const NordicTransitManifestInput& in) const;
    double rateSurchargeForPeril(const NordicTransitManifestInput& in) const;
    std::vector<std::string> validate(const NordicTransitManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
