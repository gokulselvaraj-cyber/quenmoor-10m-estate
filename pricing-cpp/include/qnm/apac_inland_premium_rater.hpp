// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland premium inputs as supplied by the quoting front ends.
struct ApacInlandPremiumInput {
    std::string premium_no{};
    std::string inland_ref{};
    double reserve_amount{};
    std::string created_ts{};
    std::string country_code{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string broker_ref{};
    double sum_insured{};
};

/// ApacInlandPremiumRater enriches apac inland premium after the broker amends the slip.
class ApacInlandPremiumRater {
public:
    explicit ApacInlandPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandPremiumInput& in) const;
    double rateLevyForTerm(const ApacInlandPremiumInput& in) const;
    double rateCommissionByClass(const ApacInlandPremiumInput& in) const;
    double rateBrokerageForPeril(const ApacInlandPremiumInput& in) const;
    double rateBrokerage(const ApacInlandPremiumInput& in) const;
    double rateLevyByClass(const ApacInlandPremiumInput& in) const;
    double rateReserve(const ApacInlandPremiumInput& in) const;
    std::vector<std::string> validate(const ApacInlandPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
