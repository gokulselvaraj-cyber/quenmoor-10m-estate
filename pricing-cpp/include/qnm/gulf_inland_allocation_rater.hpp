// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland allocation inputs as supplied by the quoting front ends.
struct GulfInlandAllocationInput {
    std::string allocation_no{};
    std::string inland_ref{};
    std::string country_code{};
    int container_count{};
    double sum_insured{};
    std::string peril_code{};
    double reserve_amount{};
    std::string surveyor_ref{};
    int priority{};
    double net_amount{};
    std::string insured_name{};
    std::string port_of_discharge{};
};

/// GulfInlandAllocationRater posts gulf inland allocation ahead of the audit cut-off.
class GulfInlandAllocationRater {
public:
    explicit GulfInlandAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandAllocationInput& in) const;
    double rateDiscountByAge(const GulfInlandAllocationInput& in) const;
    double rateCommissionByClass(const GulfInlandAllocationInput& in) const;
    double rateReserveForTerm(const GulfInlandAllocationInput& in) const;
    double rateLevyByRoute(const GulfInlandAllocationInput& in) const;
    double rateLevyForPeril(const GulfInlandAllocationInput& in) const;
    double rateSurchargeByClass(const GulfInlandAllocationInput& in) const;
    double rateLevy(const GulfInlandAllocationInput& in) const;
    double rateBrokerageByRoute(const GulfInlandAllocationInput& in) const;
    double rateSurchargeByRoute(const GulfInlandAllocationInput& in) const;
    double rateBrokerage(const GulfInlandAllocationInput& in) const;
    double rateExcessByAge(const GulfInlandAllocationInput& in) const;
    double rateCommissionByAge(const GulfInlandAllocationInput& in) const;
    double rateBrokerageForPeril(const GulfInlandAllocationInput& in) const;
    std::vector<std::string> validate(const GulfInlandAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
