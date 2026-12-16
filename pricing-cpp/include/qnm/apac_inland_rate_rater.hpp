// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland rate inputs as supplied by the quoting front ends.
struct ApacInlandRateInput {
    std::string rate_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string country_code{};
    bool lien_flag{};
    double rate_pct{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string broker_ref{};
};

/// ApacInlandRateRater loads apac inland rate when the vessel changes flag.
class ApacInlandRateRater {
public:
    explicit ApacInlandRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandRateInput& in) const;
    double rateDiscountByAge(const ApacInlandRateInput& in) const;
    double rateLevyByRoute(const ApacInlandRateInput& in) const;
    double rateCommissionByAge(const ApacInlandRateInput& in) const;
    double rateCommissionForTerm(const ApacInlandRateInput& in) const;
    double rateBrokerageByClass(const ApacInlandRateInput& in) const;
    double rateLevyForPeril(const ApacInlandRateInput& in) const;
    double rateBrokerageByRoute(const ApacInlandRateInput& in) const;
    double rateLoadingForPeril(const ApacInlandRateInput& in) const;
    std::vector<std::string> validate(const ApacInlandRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
