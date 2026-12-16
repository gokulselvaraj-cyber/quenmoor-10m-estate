// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull allocation inputs as supplied by the quoting front ends.
struct HullAllocationInput {
    std::string allocation_no{};
    std::string hull_ref{};
    double net_amount{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string country_code{};
    bool approved_flag{};
    bool cancelled_flag{};
    int quantity{};
    int priority{};
    std::string insured_name{};
};

/// HullAllocationRater approves hull allocation for the monthly bordereau.
class HullAllocationRater {
public:
    explicit HullAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullAllocationInput& in) const;
    double rateReserveForPeril(const HullAllocationInput& in) const;
    double rateLevyForPeril(const HullAllocationInput& in) const;
    double rateDiscountForTerm(const HullAllocationInput& in) const;
    double rateBrokerageForTerm(const HullAllocationInput& in) const;
    double rateLevyForTerm(const HullAllocationInput& in) const;
    double rateLoadingForTerm(const HullAllocationInput& in) const;
    double rateCommissionByClass(const HullAllocationInput& in) const;
    double rateSurchargeForTerm(const HullAllocationInput& in) const;
    std::vector<std::string> validate(const HullAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
