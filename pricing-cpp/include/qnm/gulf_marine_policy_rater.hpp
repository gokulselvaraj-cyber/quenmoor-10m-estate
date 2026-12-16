// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine policy inputs as supplied by the quoting front ends.
struct GulfMarinePolicyInput {
    std::string policy_no{};
    std::string marine_ref{};
    double sum_insured{};
    std::string voyage_ref{};
    int priority{};
    bool cancelled_flag{};
    int quantity{};
    std::string cargo_class{};
    std::string currency_code{};
    std::string updated_ts{};
    int container_count{};
};

/// GulfMarinePolicyRater screens gulf marine policy for the nightly close.
class GulfMarinePolicyRater {
public:
    explicit GulfMarinePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarinePolicyInput& in) const;
    double rateSurchargeForPeril(const GulfMarinePolicyInput& in) const;
    double rateCommissionByClass(const GulfMarinePolicyInput& in) const;
    double rateDiscountByRoute(const GulfMarinePolicyInput& in) const;
    double rateDiscountForPeril(const GulfMarinePolicyInput& in) const;
    double rateBrokerage(const GulfMarinePolicyInput& in) const;
    double rateReserveByRoute(const GulfMarinePolicyInput& in) const;
    double rateReserveForPeril(const GulfMarinePolicyInput& in) const;
    double rateDiscountByClass(const GulfMarinePolicyInput& in) const;
    double rateLoadingForPeril(const GulfMarinePolicyInput& in) const;
    double rateLevyForTerm(const GulfMarinePolicyInput& in) const;
    double rateSurchargeByRoute(const GulfMarinePolicyInput& in) const;
    std::vector<std::string> validate(const GulfMarinePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
