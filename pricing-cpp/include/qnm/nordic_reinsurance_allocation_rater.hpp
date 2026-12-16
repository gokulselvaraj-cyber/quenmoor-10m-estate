// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance allocation inputs as supplied by the quoting front ends.
struct NordicReinsuranceAllocationInput {
    std::string allocation_no{};
    std::string reinsurance_ref{};
    int quantity{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string created_by{};
    double rate_pct{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string remarks{};
};

/// NordicReinsuranceAllocationRater reverses nordic reinsurance allocation for the monthly bordereau.
class NordicReinsuranceAllocationRater {
public:
    explicit NordicReinsuranceAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceAllocationInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceAllocationInput& in) const;
    double rateDiscountByClass(const NordicReinsuranceAllocationInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceAllocationInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceAllocationInput& in) const;
    double rateSurchargeForTerm(const NordicReinsuranceAllocationInput& in) const;
    double rateLoading(const NordicReinsuranceAllocationInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
