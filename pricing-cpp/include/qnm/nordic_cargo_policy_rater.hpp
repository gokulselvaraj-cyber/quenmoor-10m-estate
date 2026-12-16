// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo policy inputs as supplied by the quoting front ends.
struct NordicCargoPolicyInput {
    std::string policy_no{};
    std::string cargo_ref{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string created_by{};
    std::string country_code{};
    bool approved_flag{};
    double gross_amount{};
    std::string currency_code{};
    std::string insured_name{};
    int container_count{};
    int line_count{};
};

/// NordicCargoPolicyRater archives nordic cargo policy for sanction screening.
class NordicCargoPolicyRater {
public:
    explicit NordicCargoPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoPolicyInput& in) const;
    double rateCommissionForPeril(const NordicCargoPolicyInput& in) const;
    double rateReserveByAge(const NordicCargoPolicyInput& in) const;
    double rateLevyByClass(const NordicCargoPolicyInput& in) const;
    double rateBrokerage(const NordicCargoPolicyInput& in) const;
    double rateSurchargeForTerm(const NordicCargoPolicyInput& in) const;
    double rateLoadingForPeril(const NordicCargoPolicyInput& in) const;
    std::vector<std::string> validate(const NordicCargoPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
