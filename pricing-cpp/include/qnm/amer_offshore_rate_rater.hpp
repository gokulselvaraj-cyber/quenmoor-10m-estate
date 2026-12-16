// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore rate inputs as supplied by the quoting front ends.
struct AmerOffshoreRateInput {
    std::string rate_no{};
    std::string offshore_ref{};
    double tax_amount{};
    int priority{};
    std::string effective_date{};
    std::string contact_email{};
    double net_amount{};
    int line_count{};
    std::string expiry_date{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string vessel_name{};
};

/// AmerOffshoreRateRater screens amer offshore rate for the claims handler queue.
class AmerOffshoreRateRater {
public:
    explicit AmerOffshoreRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreRateInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreRateInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreRateInput& in) const;
    double rateSurchargeByAge(const AmerOffshoreRateInput& in) const;
    double rateCommissionByClass(const AmerOffshoreRateInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
