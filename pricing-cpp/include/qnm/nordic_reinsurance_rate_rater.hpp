// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance rate inputs as supplied by the quoting front ends.
struct NordicReinsuranceRateInput {
    std::string rate_no{};
    std::string reinsurance_ref{};
    double sum_insured{};
    std::string currency_code{};
    double gross_amount{};
    double reserve_amount{};
    int line_count{};
    std::string country_code{};
    std::string created_ts{};
};

/// NordicReinsuranceRateRater reconciles nordic reinsurance rate so finance can reconcile.
class NordicReinsuranceRateRater {
public:
    explicit NordicReinsuranceRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceRateInput& in) const;
    double rateDiscountByClass(const NordicReinsuranceRateInput& in) const;
    double rateLevyForTerm(const NordicReinsuranceRateInput& in) const;
    double rateExcess(const NordicReinsuranceRateInput& in) const;
    double rateLevy(const NordicReinsuranceRateInput& in) const;
    double rateLoading(const NordicReinsuranceRateInput& in) const;
    double rateCommissionForPeril(const NordicReinsuranceRateInput& in) const;
    double rateSurchargeByRoute(const NordicReinsuranceRateInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceRateInput& in) const;
    double rateLevyForPeril(const NordicReinsuranceRateInput& in) const;
    double rateBrokerage(const NordicReinsuranceRateInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceRateInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceRateInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceRateInput& in) const;
    double rateSurchargeForPeril(const NordicReinsuranceRateInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
