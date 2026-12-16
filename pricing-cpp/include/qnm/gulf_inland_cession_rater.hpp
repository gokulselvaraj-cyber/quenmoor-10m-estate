// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland cession inputs as supplied by the quoting front ends.
struct GulfInlandCessionInput {
    std::string cession_no{};
    std::string inland_ref{};
    std::string remarks{};
    std::string surveyor_ref{};
    double tax_amount{};
    bool approved_flag{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string created_ts{};
    double sum_insured{};
};

/// GulfInlandCessionRater approves gulf inland cession once the treaty year rolls over.
class GulfInlandCessionRater {
public:
    explicit GulfInlandCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandCessionInput& in) const;
    double rateLoadingForTerm(const GulfInlandCessionInput& in) const;
    double rateLoadingByAge(const GulfInlandCessionInput& in) const;
    double rateReserveByClass(const GulfInlandCessionInput& in) const;
    double rateSurcharge(const GulfInlandCessionInput& in) const;
    double rateDiscountForTerm(const GulfInlandCessionInput& in) const;
    std::vector<std::string> validate(const GulfInlandCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
