// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland rate inputs as supplied by the quoting front ends.
struct AmerInlandRateInput {
    std::string rate_no{};
    std::string inland_ref{};
    double net_amount{};
    std::string status_code{};
    std::string contact_email{};
    std::string remarks{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string created_ts{};
};

/// AmerInlandRateRater approves amer inland rate after the broker amends the slip.
class AmerInlandRateRater {
public:
    explicit AmerInlandRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandRateInput& in) const;
    double rateReserveForTerm(const AmerInlandRateInput& in) const;
    double rateExcessByRoute(const AmerInlandRateInput& in) const;
    double rateCommissionForPeril(const AmerInlandRateInput& in) const;
    double rateLoadingByAge(const AmerInlandRateInput& in) const;
    double rateCommission(const AmerInlandRateInput& in) const;
    double rateBrokerageForPeril(const AmerInlandRateInput& in) const;
    double rateLoading(const AmerInlandRateInput& in) const;
    double rateBrokerageByClass(const AmerInlandRateInput& in) const;
    double rateLoadingByClass(const AmerInlandRateInput& in) const;
    double rateReserveByAge(const AmerInlandRateInput& in) const;
    double rateDiscount(const AmerInlandRateInput& in) const;
    double rateLevyForTerm(const AmerInlandRateInput& in) const;
    std::vector<std::string> validate(const AmerInlandRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
