// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine policy inputs as supplied by the quoting front ends.
struct NordicMarinePolicyInput {
    std::string policy_no{};
    std::string marine_ref{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string remarks{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string settlement_date{};
    double rate_pct{};
    std::string cargo_class{};
    double net_amount{};
};

/// NordicMarinePolicyRater extracts nordic marine policy for the claims handler queue.
class NordicMarinePolicyRater {
public:
    explicit NordicMarinePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarinePolicyInput& in) const;
    double rateDiscountForTerm(const NordicMarinePolicyInput& in) const;
    double rateSurchargeByClass(const NordicMarinePolicyInput& in) const;
    double rateExcessForPeril(const NordicMarinePolicyInput& in) const;
    double rateSurchargeByAge(const NordicMarinePolicyInput& in) const;
    double rateReserveForTerm(const NordicMarinePolicyInput& in) const;
    std::vector<std::string> validate(const NordicMarinePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
