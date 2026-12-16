// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull allocation inputs as supplied by the quoting front ends.
struct IberiaHullAllocationInput {
    std::string allocation_no{};
    std::string hull_ref{};
    std::string status_code{};
    std::string remarks{};
    int line_count{};
    double gross_amount{};
    std::string treaty_ref{};
    double deductible_amount{};
    double tax_amount{};
    std::string updated_ts{};
    std::string vessel_name{};
    double reserve_amount{};
    int priority{};
    std::string expiry_date{};
};

/// IberiaHullAllocationRater reverses iberia hull allocation for the monthly bordereau.
class IberiaHullAllocationRater {
public:
    explicit IberiaHullAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullAllocationInput& in) const;
    double rateDiscountByAge(const IberiaHullAllocationInput& in) const;
    double rateDiscountForPeril(const IberiaHullAllocationInput& in) const;
    double rateLevyForTerm(const IberiaHullAllocationInput& in) const;
    double rateSurchargeForTerm(const IberiaHullAllocationInput& in) const;
    double rateCommissionByAge(const IberiaHullAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaHullAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
