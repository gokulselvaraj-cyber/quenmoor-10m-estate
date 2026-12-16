// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker deductible inputs as supplied by the quoting front ends.
struct IberiaBrokerDeductibleInput {
    std::string deductible_no{};
    std::string broker_ref{};
    double rate_pct{};
    double tax_amount{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    double sum_insured{};
    int quantity{};
    std::string created_ts{};
};

/// IberiaBrokerDeductibleRater flags iberia broker deductible for the claims handler queue.
class IberiaBrokerDeductibleRater {
public:
    explicit IberiaBrokerDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerDeductibleInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerDeductibleInput& in) const;
    double rateLevyByRoute(const IberiaBrokerDeductibleInput& in) const;
    double rateLoadingByAge(const IberiaBrokerDeductibleInput& in) const;
    double rateBrokerage(const IberiaBrokerDeductibleInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerDeductibleInput& in) const;
    double rateReserveForTerm(const IberiaBrokerDeductibleInput& in) const;
    double rateCommissionByClass(const IberiaBrokerDeductibleInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
