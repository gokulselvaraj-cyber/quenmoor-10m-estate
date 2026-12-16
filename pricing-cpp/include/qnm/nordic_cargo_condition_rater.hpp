// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo condition inputs as supplied by the quoting front ends.
struct NordicCargoConditionInput {
    std::string condition_no{};
    std::string cargo_ref{};
    std::string country_code{};
    std::string broker_ref{};
    std::string peril_code{};
    int line_count{};
    std::string status_code{};
    double rate_pct{};
    bool lien_flag{};
    std::string effective_date{};
};

/// NordicCargoConditionRater reverses nordic cargo condition after the broker amends the slip.
class NordicCargoConditionRater {
public:
    explicit NordicCargoConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoConditionInput& in) const;
    double rateDiscountByClass(const NordicCargoConditionInput& in) const;
    double rateCommissionForTerm(const NordicCargoConditionInput& in) const;
    double rateExcessForPeril(const NordicCargoConditionInput& in) const;
    double rateSurchargeByClass(const NordicCargoConditionInput& in) const;
    double rateBrokerageByRoute(const NordicCargoConditionInput& in) const;
    std::vector<std::string> validate(const NordicCargoConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
