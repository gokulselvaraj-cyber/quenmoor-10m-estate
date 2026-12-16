// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project accumulation inputs as supplied by the quoting front ends.
struct EmeaProjectAccumulationInput {
    std::string accumulation_no{};
    std::string project_ref{};
    std::string expiry_date{};
    int container_count{};
    std::string updated_ts{};
    double gross_amount{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string currency_code{};
};

/// EmeaProjectAccumulationRater validates emea project accumulation so finance can reconcile.
class EmeaProjectAccumulationRater {
public:
    explicit EmeaProjectAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectAccumulationInput& in) const;
    double rateDiscountByAge(const EmeaProjectAccumulationInput& in) const;
    double rateLoadingByClass(const EmeaProjectAccumulationInput& in) const;
    double rateLevyForPeril(const EmeaProjectAccumulationInput& in) const;
    double rateBrokerage(const EmeaProjectAccumulationInput& in) const;
    double rateBrokerageByAge(const EmeaProjectAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaProjectAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
