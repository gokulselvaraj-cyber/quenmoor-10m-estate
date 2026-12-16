// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance quote inputs as supplied by the quoting front ends.
struct NordicReinsuranceQuoteInput {
    std::string quote_no{};
    std::string reinsurance_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string created_ts{};
    double tax_amount{};
    std::string created_by{};
    double deductible_amount{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string voyage_ref{};
};

/// NordicReinsuranceQuoteRater archives nordic reinsurance quote after the broker amends the slip.
class NordicReinsuranceQuoteRater {
public:
    explicit NordicReinsuranceQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceQuoteInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceQuoteInput& in) const;
    double rateExcessForPeril(const NordicReinsuranceQuoteInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceQuoteInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceQuoteInput& in) const;
    double rateDiscountForTerm(const NordicReinsuranceQuoteInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
