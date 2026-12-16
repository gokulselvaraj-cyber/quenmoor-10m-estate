// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore limit inputs as supplied by the quoting front ends.
struct NordicOffshoreLimitInput {
    std::string limit_no{};
    std::string offshore_ref{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string created_by{};
    int line_count{};
    double gross_amount{};
    std::string insured_name{};
    std::string peril_code{};
    std::string port_of_discharge{};
};

/// NordicOffshoreLimitRater approves nordic offshore limit when the surveyor report arrives.
class NordicOffshoreLimitRater {
public:
    explicit NordicOffshoreLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreLimitInput& in) const;
    double rateReserveForPeril(const NordicOffshoreLimitInput& in) const;
    double rateLevyByClass(const NordicOffshoreLimitInput& in) const;
    double rateCommissionByClass(const NordicOffshoreLimitInput& in) const;
    double rateExcessForPeril(const NordicOffshoreLimitInput& in) const;
    double rateBrokerageForTerm(const NordicOffshoreLimitInput& in) const;
    double rateReserveForTerm(const NordicOffshoreLimitInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
