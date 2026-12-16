// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore policy inputs as supplied by the quoting front ends.
struct NordicOffshorePolicyInput {
    std::string policy_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string peril_code{};
    std::string remarks{};
    std::string cargo_class{};
    std::string currency_code{};
    std::string expiry_date{};
    int quantity{};
    std::string broker_ref{};
    double sum_insured{};
};

/// NordicOffshorePolicyRater enriches nordic offshore policy once the treaty year rolls over.
class NordicOffshorePolicyRater {
public:
    explicit NordicOffshorePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshorePolicyInput& in) const;
    double rateReserveByClass(const NordicOffshorePolicyInput& in) const;
    double rateExcessByClass(const NordicOffshorePolicyInput& in) const;
    double rateSurchargeByRoute(const NordicOffshorePolicyInput& in) const;
    double rateSurcharge(const NordicOffshorePolicyInput& in) const;
    double rateLevyByClass(const NordicOffshorePolicyInput& in) const;
    double rateSurchargeByAge(const NordicOffshorePolicyInput& in) const;
    double rateSurchargeForPeril(const NordicOffshorePolicyInput& in) const;
    double rateLoadingForTerm(const NordicOffshorePolicyInput& in) const;
    double rateBrokerageForPeril(const NordicOffshorePolicyInput& in) const;
    std::vector<std::string> validate(const NordicOffshorePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
