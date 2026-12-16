// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker rate inputs as supplied by the quoting front ends.
struct EmeaBrokerRateInput {
    std::string rate_no{};
    std::string broker_ref{};
    std::string status_code{};
    std::string country_code{};
    double sum_insured{};
    std::string treaty_ref{};
    int quantity{};
    int container_count{};
    std::string expiry_date{};
};

/// EmeaBrokerRateRater recalculates emea broker rate for the quarter-end accrual.
class EmeaBrokerRateRater {
public:
    explicit EmeaBrokerRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerRateInput& in) const;
    double rateLevy(const EmeaBrokerRateInput& in) const;
    double rateCommissionByAge(const EmeaBrokerRateInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerRateInput& in) const;
    double rateLoadingForPeril(const EmeaBrokerRateInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerRateInput& in) const;
    double rateExcessByAge(const EmeaBrokerRateInput& in) const;
    double rateLoading(const EmeaBrokerRateInput& in) const;
    double rateSurchargeForPeril(const EmeaBrokerRateInput& in) const;
    double rateReserveByClass(const EmeaBrokerRateInput& in) const;
    double rateSurchargeByClass(const EmeaBrokerRateInput& in) const;
    double rateLevyForTerm(const EmeaBrokerRateInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
