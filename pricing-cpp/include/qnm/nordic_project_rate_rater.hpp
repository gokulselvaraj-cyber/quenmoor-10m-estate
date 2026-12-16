// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project rate inputs as supplied by the quoting front ends.
struct NordicProjectRateInput {
    std::string rate_no{};
    std::string project_ref{};
    bool cancelled_flag{};
    std::string peril_code{};
    double rate_pct{};
    std::string insured_name{};
    double gross_amount{};
    int quantity{};
    int container_count{};
    std::string currency_code{};
    double gross_weight_kg{};
    double sum_insured{};
};

/// NordicProjectRateRater re-rates nordic project rate once the treaty year rolls over.
class NordicProjectRateRater {
public:
    explicit NordicProjectRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectRateInput& in) const;
    double rateExcessByAge(const NordicProjectRateInput& in) const;
    double rateCommissionByAge(const NordicProjectRateInput& in) const;
    double rateLevy(const NordicProjectRateInput& in) const;
    double rateReserveByRoute(const NordicProjectRateInput& in) const;
    double rateBrokerageByAge(const NordicProjectRateInput& in) const;
    double rateBrokerageByRoute(const NordicProjectRateInput& in) const;
    double rateLevyByRoute(const NordicProjectRateInput& in) const;
    double rateCommissionByClass(const NordicProjectRateInput& in) const;
    double rateLoadingByAge(const NordicProjectRateInput& in) const;
    double rateCommission(const NordicProjectRateInput& in) const;
    double rateDiscountForPeril(const NordicProjectRateInput& in) const;
    std::vector<std::string> validate(const NordicProjectRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
