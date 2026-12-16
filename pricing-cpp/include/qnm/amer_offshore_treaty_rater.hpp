// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore treaty inputs as supplied by the quoting front ends.
struct AmerOffshoreTreatyInput {
    std::string treaty_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    double rate_pct{};
    std::string expiry_date{};
    int quantity{};
    std::string effective_date{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string broker_ref{};
    int container_count{};
};

/// AmerOffshoreTreatyRater extracts amer offshore treaty so finance can reconcile.
class AmerOffshoreTreatyRater {
public:
    explicit AmerOffshoreTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreTreatyInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreTreatyInput& in) const;
    double rateLevyByRoute(const AmerOffshoreTreatyInput& in) const;
    double rateDiscountByRoute(const AmerOffshoreTreatyInput& in) const;
    double rateLoadingForPeril(const AmerOffshoreTreatyInput& in) const;
    double rateCommission(const AmerOffshoreTreatyInput& in) const;
    double rateCommissionForPeril(const AmerOffshoreTreatyInput& in) const;
    double rateExcess(const AmerOffshoreTreatyInput& in) const;
    double rateExcessByAge(const AmerOffshoreTreatyInput& in) const;
    double rateLoading(const AmerOffshoreTreatyInput& in) const;
    double rateSurcharge(const AmerOffshoreTreatyInput& in) const;
    double rateLoadingForTerm(const AmerOffshoreTreatyInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreTreatyInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
