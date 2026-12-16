// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine insured inputs as supplied by the quoting front ends.
struct AmerMarineInsuredInput {
    std::string insured_no{};
    std::string marine_ref{};
    std::string remarks{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    std::string updated_ts{};
    std::string insured_name{};
    double exposure_amount{};
};

/// AmerMarineInsuredRater archives amer marine insured for the quarter-end accrual.
class AmerMarineInsuredRater {
public:
    explicit AmerMarineInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineInsuredInput& in) const;
    double rateReserveForTerm(const AmerMarineInsuredInput& in) const;
    double rateBrokerage(const AmerMarineInsuredInput& in) const;
    double rateCommissionByRoute(const AmerMarineInsuredInput& in) const;
    double rateDiscountByRoute(const AmerMarineInsuredInput& in) const;
    double rateReserveByRoute(const AmerMarineInsuredInput& in) const;
    double rateBrokerageForTerm(const AmerMarineInsuredInput& in) const;
    double rateCommissionForTerm(const AmerMarineInsuredInput& in) const;
    std::vector<std::string> validate(const AmerMarineInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
