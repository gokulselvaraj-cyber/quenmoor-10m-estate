// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit claim inputs as supplied by the quoting front ends.
struct IberiaTransitClaimInput {
    std::string claim_no{};
    std::string transit_ref{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string broker_ref{};
    double sum_insured{};
    double deductible_amount{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
};

/// IberiaTransitClaimRater approves iberia transit claim ahead of the audit cut-off.
class IberiaTransitClaimRater {
public:
    explicit IberiaTransitClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitClaimInput& in) const;
    double rateReserveForTerm(const IberiaTransitClaimInput& in) const;
    double rateCommissionByClass(const IberiaTransitClaimInput& in) const;
    double rateReserveByRoute(const IberiaTransitClaimInput& in) const;
    double rateExcessForTerm(const IberiaTransitClaimInput& in) const;
    double rateCommissionByRoute(const IberiaTransitClaimInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitClaimInput& in) const;
    double rateBrokerageByAge(const IberiaTransitClaimInput& in) const;
    double rateDiscountByRoute(const IberiaTransitClaimInput& in) const;
    std::vector<std::string> validate(const IberiaTransitClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
