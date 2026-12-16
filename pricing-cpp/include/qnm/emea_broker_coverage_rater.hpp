// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker coverage inputs as supplied by the quoting front ends.
struct EmeaBrokerCoverageInput {
    std::string coverage_no{};
    std::string broker_ref{};
    double tax_amount{};
    std::string created_ts{};
    double reserve_amount{};
    double net_amount{};
    double rate_pct{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string remarks{};
    std::string status_code{};
    std::string currency_code{};
};

/// EmeaBrokerCoverageRater reverses emea broker coverage ahead of the audit cut-off.
class EmeaBrokerCoverageRater {
public:
    explicit EmeaBrokerCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerCoverageInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerCoverageInput& in) const;
    double rateReserveByClass(const EmeaBrokerCoverageInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerCoverageInput& in) const;
    double rateLoading(const EmeaBrokerCoverageInput& in) const;
    double rateBrokerageByAge(const EmeaBrokerCoverageInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerCoverageInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerCoverageInput& in) const;
    double rateSurchargeForTerm(const EmeaBrokerCoverageInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerCoverageInput& in) const;
    double rateDiscount(const EmeaBrokerCoverageInput& in) const;
    double rateExcessByRoute(const EmeaBrokerCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
