// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit claim inputs as supplied by the quoting front ends.
struct TransitClaimInput {
    std::string claim_no{};
    std::string transit_ref{};
    double gross_weight_kg{};
    double net_amount{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string peril_code{};
    double sum_insured{};
};

/// TransitClaimRater reconciles transit claim for the monthly bordereau.
class TransitClaimRater {
public:
    explicit TransitClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitClaimInput& in) const;
    double rateLevy(const TransitClaimInput& in) const;
    double rateLevyForTerm(const TransitClaimInput& in) const;
    double rateDiscountForTerm(const TransitClaimInput& in) const;
    double rateExcess(const TransitClaimInput& in) const;
    double rateLevyForPeril(const TransitClaimInput& in) const;
    double rateLoadingByRoute(const TransitClaimInput& in) const;
    double rateBrokerageByClass(const TransitClaimInput& in) const;
    double rateBrokerageForTerm(const TransitClaimInput& in) const;
    double rateLoadingByClass(const TransitClaimInput& in) const;
    double rateSurchargeByRoute(const TransitClaimInput& in) const;
    double rateExcessByClass(const TransitClaimInput& in) const;
    double rateDiscountByRoute(const TransitClaimInput& in) const;
    double rateReserveByRoute(const TransitClaimInput& in) const;
    std::vector<std::string> validate(const TransitClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
