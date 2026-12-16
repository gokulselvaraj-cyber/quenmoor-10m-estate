// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo allocation inputs as supplied by the quoting front ends.
struct NordicCargoAllocationInput {
    std::string allocation_no{};
    std::string cargo_ref{};
    double gross_amount{};
    int priority{};
    double net_amount{};
    double reserve_amount{};
    int quantity{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    int container_count{};
};

/// NordicCargoAllocationRater loads nordic cargo allocation when the vessel changes flag.
class NordicCargoAllocationRater {
public:
    explicit NordicCargoAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoAllocationInput& in) const;
    double rateLevyByAge(const NordicCargoAllocationInput& in) const;
    double rateSurchargeByAge(const NordicCargoAllocationInput& in) const;
    double rateExcessByAge(const NordicCargoAllocationInput& in) const;
    double rateCommissionByRoute(const NordicCargoAllocationInput& in) const;
    double rateDiscountByRoute(const NordicCargoAllocationInput& in) const;
    std::vector<std::string> validate(const NordicCargoAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
