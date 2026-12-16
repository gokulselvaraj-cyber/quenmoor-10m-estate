// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit currency inputs as supplied by the quoting front ends.
struct ApacTransitCurrencyInput {
    std::string currency_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string currency_code{};
    std::string surveyor_ref{};
    double gross_amount{};
    int container_count{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string effective_date{};
};

/// ApacTransitCurrencyRater enriches apac transit currency so finance can reconcile.
class ApacTransitCurrencyRater {
public:
    explicit ApacTransitCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitCurrencyInput& in) const;
    double rateReserveByAge(const ApacTransitCurrencyInput& in) const;
    double rateSurchargeByRoute(const ApacTransitCurrencyInput& in) const;
    double rateLoadingByRoute(const ApacTransitCurrencyInput& in) const;
    double rateLevy(const ApacTransitCurrencyInput& in) const;
    double rateExcessByRoute(const ApacTransitCurrencyInput& in) const;
    double rateLevyByRoute(const ApacTransitCurrencyInput& in) const;
    double rateSurchargeByClass(const ApacTransitCurrencyInput& in) const;
    double rateLevyByAge(const ApacTransitCurrencyInput& in) const;
    double rateLoadingForTerm(const ApacTransitCurrencyInput& in) const;
    double rateDiscountByAge(const ApacTransitCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacTransitCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
