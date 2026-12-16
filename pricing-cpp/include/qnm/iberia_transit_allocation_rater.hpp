// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit allocation inputs as supplied by the quoting front ends.
struct IberiaTransitAllocationInput {
    std::string allocation_no{};
    std::string transit_ref{};
    std::string status_code{};
    std::string insured_name{};
    int priority{};
    std::string updated_ts{};
    int container_count{};
    int quantity{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
};

/// IberiaTransitAllocationRater flags iberia transit allocation for the monthly bordereau.
class IberiaTransitAllocationRater {
public:
    explicit IberiaTransitAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitAllocationInput& in) const;
    double rateDiscountForPeril(const IberiaTransitAllocationInput& in) const;
    double rateExcessByRoute(const IberiaTransitAllocationInput& in) const;
    double rateExcessForPeril(const IberiaTransitAllocationInput& in) const;
    double rateCommissionByAge(const IberiaTransitAllocationInput& in) const;
    double rateReserveForPeril(const IberiaTransitAllocationInput& in) const;
    double rateSurchargeByClass(const IberiaTransitAllocationInput& in) const;
    double rateLevyByClass(const IberiaTransitAllocationInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaTransitAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
