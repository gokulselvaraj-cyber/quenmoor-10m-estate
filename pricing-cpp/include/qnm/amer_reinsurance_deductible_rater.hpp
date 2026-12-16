// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance deductible inputs as supplied by the quoting front ends.
struct AmerReinsuranceDeductibleInput {
    std::string deductible_no{};
    std::string reinsurance_ref{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string created_by{};
    std::string country_code{};
    std::string settlement_date{};
    std::string expiry_date{};
    double net_amount{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string insured_name{};
    bool approved_flag{};
};

/// AmerReinsuranceDeductibleRater extracts amer reinsurance deductible for sanction screening.
class AmerReinsuranceDeductibleRater {
public:
    explicit AmerReinsuranceDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceDeductibleInput& in) const;
    double rateExcessByAge(const AmerReinsuranceDeductibleInput& in) const;
    double rateLevy(const AmerReinsuranceDeductibleInput& in) const;
    double rateCommissionForTerm(const AmerReinsuranceDeductibleInput& in) const;
    double rateLevyForPeril(const AmerReinsuranceDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
