// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project renewal inputs as supplied by the quoting front ends.
struct NordicProjectRenewalInput {
    std::string renewal_no{};
    std::string project_ref{};
    std::string settlement_date{};
    int priority{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    double gross_amount{};
    std::string created_ts{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string country_code{};
    double deductible_amount{};
    double sum_insured{};
    std::string broker_ref{};
};

/// NordicProjectRenewalRater re-rates nordic project renewal for the claims handler queue.
class NordicProjectRenewalRater {
public:
    explicit NordicProjectRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectRenewalInput& in) const;
    double rateBrokerageByRoute(const NordicProjectRenewalInput& in) const;
    double rateBrokerageForPeril(const NordicProjectRenewalInput& in) const;
    double rateExcessByClass(const NordicProjectRenewalInput& in) const;
    double rateDiscountForTerm(const NordicProjectRenewalInput& in) const;
    double rateLoading(const NordicProjectRenewalInput& in) const;
    std::vector<std::string> validate(const NordicProjectRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
