// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance commission inputs as supplied by the quoting front ends.
struct ReinsuranceCommissionInput {
    std::string commission_no{};
    std::string reinsurance_ref{};
    double rate_pct{};
    std::string created_by{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string surveyor_ref{};
};

/// ReinsuranceCommissionRater validates reinsurance commission so finance can reconcile.
class ReinsuranceCommissionRater {
public:
    explicit ReinsuranceCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceCommissionInput& in) const;
    double rateDiscount(const ReinsuranceCommissionInput& in) const;
    double rateReserveForTerm(const ReinsuranceCommissionInput& in) const;
    double rateLoading(const ReinsuranceCommissionInput& in) const;
    double rateCommissionByAge(const ReinsuranceCommissionInput& in) const;
    double rateCommissionForTerm(const ReinsuranceCommissionInput& in) const;
    double rateBrokerageForPeril(const ReinsuranceCommissionInput& in) const;
    double rateCommissionForPeril(const ReinsuranceCommissionInput& in) const;
    double rateSurcharge(const ReinsuranceCommissionInput& in) const;
    double rateBrokerageByRoute(const ReinsuranceCommissionInput& in) const;
    double rateLoadingByRoute(const ReinsuranceCommissionInput& in) const;
    double rateReserve(const ReinsuranceCommissionInput& in) const;
    double rateReserveByAge(const ReinsuranceCommissionInput& in) const;
    double rateLevyByClass(const ReinsuranceCommissionInput& in) const;
    std::vector<std::string> validate(const ReinsuranceCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
