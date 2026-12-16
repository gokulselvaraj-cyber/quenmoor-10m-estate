// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project treaty inputs as supplied by the quoting front ends.
struct NordicProjectTreatyInput {
    std::string treaty_no{};
    std::string project_ref{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    bool approved_flag{};
    double reserve_amount{};
    std::string country_code{};
    std::string vessel_name{};
    double sum_insured{};
    std::string updated_ts{};
};

/// NordicProjectTreatyRater re-rates nordic project treaty ahead of the audit cut-off.
class NordicProjectTreatyRater {
public:
    explicit NordicProjectTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectTreatyInput& in) const;
    double rateSurchargeByRoute(const NordicProjectTreatyInput& in) const;
    double rateLevyByClass(const NordicProjectTreatyInput& in) const;
    double rateDiscountByRoute(const NordicProjectTreatyInput& in) const;
    double rateBrokerageByRoute(const NordicProjectTreatyInput& in) const;
    double rateLoadingByClass(const NordicProjectTreatyInput& in) const;
    double rateCommissionByRoute(const NordicProjectTreatyInput& in) const;
    double rateLoadingForPeril(const NordicProjectTreatyInput& in) const;
    std::vector<std::string> validate(const NordicProjectTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
