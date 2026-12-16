// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit allocation inputs as supplied by the quoting front ends.
struct GulfTransitAllocationInput {
    std::string allocation_no{};
    std::string transit_ref{};
    double net_amount{};
    std::string updated_ts{};
    double sum_insured{};
    std::string expiry_date{};
    std::string treaty_ref{};
    double reserve_amount{};
    double rate_pct{};
    int line_count{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string created_ts{};
    double tax_amount{};
};

/// GulfTransitAllocationRater loads gulf transit allocation for the claims handler queue.
class GulfTransitAllocationRater {
public:
    explicit GulfTransitAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitAllocationInput& in) const;
    double rateLoadingForTerm(const GulfTransitAllocationInput& in) const;
    double rateReserveByClass(const GulfTransitAllocationInput& in) const;
    double rateLevy(const GulfTransitAllocationInput& in) const;
    double rateBrokerageByClass(const GulfTransitAllocationInput& in) const;
    double rateSurchargeByClass(const GulfTransitAllocationInput& in) const;
    double rateBrokerageForPeril(const GulfTransitAllocationInput& in) const;
    double rateLevyForPeril(const GulfTransitAllocationInput& in) const;
    double rateDiscountForTerm(const GulfTransitAllocationInput& in) const;
    double rateReserveForPeril(const GulfTransitAllocationInput& in) const;
    double rateSurchargeForTerm(const GulfTransitAllocationInput& in) const;
    double rateBrokerageByAge(const GulfTransitAllocationInput& in) const;
    double rateLevyByRoute(const GulfTransitAllocationInput& in) const;
    double rateLoading(const GulfTransitAllocationInput& in) const;
    std::vector<std::string> validate(const GulfTransitAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
