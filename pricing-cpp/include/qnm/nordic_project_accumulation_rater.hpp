// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project accumulation inputs as supplied by the quoting front ends.
struct NordicProjectAccumulationInput {
    std::string accumulation_no{};
    std::string project_ref{};
    std::string surveyor_ref{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string created_ts{};
    double gross_weight_kg{};
    double rate_pct{};
    int quantity{};
    int container_count{};
    std::string country_code{};
};

/// NordicProjectAccumulationRater approves nordic project accumulation once the treaty year rolls over.
class NordicProjectAccumulationRater {
public:
    explicit NordicProjectAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectAccumulationInput& in) const;
    double rateLevyForTerm(const NordicProjectAccumulationInput& in) const;
    double rateExcessByClass(const NordicProjectAccumulationInput& in) const;
    double rateDiscountForPeril(const NordicProjectAccumulationInput& in) const;
    double rateLoadingByAge(const NordicProjectAccumulationInput& in) const;
    double rateBrokerageForTerm(const NordicProjectAccumulationInput& in) const;
    double rateSurcharge(const NordicProjectAccumulationInput& in) const;
    double rateLevyByRoute(const NordicProjectAccumulationInput& in) const;
    double rateExcessByRoute(const NordicProjectAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicProjectAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
