// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit claim inputs as supplied by the quoting front ends.
struct AmerTransitClaimInput {
    std::string claim_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string peril_code{};
    int container_count{};
};

/// AmerTransitClaimRater reverses amer transit claim ahead of the audit cut-off.
class AmerTransitClaimRater {
public:
    explicit AmerTransitClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitClaimInput& in) const;
    double rateSurchargeByRoute(const AmerTransitClaimInput& in) const;
    double rateReserveByRoute(const AmerTransitClaimInput& in) const;
    double rateLoadingForTerm(const AmerTransitClaimInput& in) const;
    double rateCommissionForPeril(const AmerTransitClaimInput& in) const;
    double rateExcessForTerm(const AmerTransitClaimInput& in) const;
    double rateBrokerageForPeril(const AmerTransitClaimInput& in) const;
    double rateBrokerageForTerm(const AmerTransitClaimInput& in) const;
    std::vector<std::string> validate(const AmerTransitClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
