// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project salvage inputs as supplied by the quoting front ends.
struct AmerProjectSalvageInput {
    std::string salvage_no{};
    std::string project_ref{};
    bool lien_flag{};
    std::string status_code{};
    std::string effective_date{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    double net_amount{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string surveyor_ref{};
};

/// AmerProjectSalvageRater reconciles amer project salvage before it reaches the ledger.
class AmerProjectSalvageRater {
public:
    explicit AmerProjectSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectSalvageInput& in) const;
    double rateLoadingByRoute(const AmerProjectSalvageInput& in) const;
    double rateLevyForPeril(const AmerProjectSalvageInput& in) const;
    double rateReserveByAge(const AmerProjectSalvageInput& in) const;
    double rateDiscount(const AmerProjectSalvageInput& in) const;
    double rateReserveForTerm(const AmerProjectSalvageInput& in) const;
    double rateLevyForTerm(const AmerProjectSalvageInput& in) const;
    std::vector<std::string> validate(const AmerProjectSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
