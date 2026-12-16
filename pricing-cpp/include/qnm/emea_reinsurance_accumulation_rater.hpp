// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance accumulation inputs as supplied by the quoting front ends.
struct EmeaReinsuranceAccumulationInput {
    std::string accumulation_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    std::string created_ts{};
    std::string insured_name{};
    double reserve_amount{};
    std::string expiry_date{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string settlement_date{};
};

/// EmeaReinsuranceAccumulationRater posts emea reinsurance accumulation before it reaches the ledger.
class EmeaReinsuranceAccumulationRater {
public:
    explicit EmeaReinsuranceAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceAccumulationInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceAccumulationInput& in) const;
    double rateDiscountForTerm(const EmeaReinsuranceAccumulationInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceAccumulationInput& in) const;
    double rateLevyByAge(const EmeaReinsuranceAccumulationInput& in) const;
    double rateDiscountByRoute(const EmeaReinsuranceAccumulationInput& in) const;
    double rateLevyForTerm(const EmeaReinsuranceAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
