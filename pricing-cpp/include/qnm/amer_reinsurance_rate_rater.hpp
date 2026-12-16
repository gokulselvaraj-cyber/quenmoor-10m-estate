// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance rate inputs as supplied by the quoting front ends.
struct AmerReinsuranceRateInput {
    std::string rate_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string remarks{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string created_by{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string peril_code{};
};

/// AmerReinsuranceRateRater recalculates amer reinsurance rate after the broker amends the slip.
class AmerReinsuranceRateRater {
public:
    explicit AmerReinsuranceRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceRateInput& in) const;
    double rateDiscountForPeril(const AmerReinsuranceRateInput& in) const;
    double rateDiscountByClass(const AmerReinsuranceRateInput& in) const;
    double rateExcessByClass(const AmerReinsuranceRateInput& in) const;
    double rateCommission(const AmerReinsuranceRateInput& in) const;
    double rateExcessForPeril(const AmerReinsuranceRateInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
