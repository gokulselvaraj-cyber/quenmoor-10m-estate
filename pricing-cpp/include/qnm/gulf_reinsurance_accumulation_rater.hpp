// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance accumulation inputs as supplied by the quoting front ends.
struct GulfReinsuranceAccumulationInput {
    std::string accumulation_no{};
    std::string reinsurance_ref{};
    double tax_amount{};
    std::string insured_name{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string settlement_date{};
    double deductible_amount{};
    std::string status_code{};
    int priority{};
};

/// GulfReinsuranceAccumulationRater screens gulf reinsurance accumulation so finance can reconcile.
class GulfReinsuranceAccumulationRater {
public:
    explicit GulfReinsuranceAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceAccumulationInput& in) const;
    double rateExcessForTerm(const GulfReinsuranceAccumulationInput& in) const;
    double rateSurcharge(const GulfReinsuranceAccumulationInput& in) const;
    double rateDiscountByAge(const GulfReinsuranceAccumulationInput& in) const;
    double rateReserveByAge(const GulfReinsuranceAccumulationInput& in) const;
    double rateLevy(const GulfReinsuranceAccumulationInput& in) const;
    double rateLoading(const GulfReinsuranceAccumulationInput& in) const;
    double rateExcessByClass(const GulfReinsuranceAccumulationInput& in) const;
    double rateCommissionByAge(const GulfReinsuranceAccumulationInput& in) const;
    double rateExcessByRoute(const GulfReinsuranceAccumulationInput& in) const;
    double rateExcessForPeril(const GulfReinsuranceAccumulationInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
