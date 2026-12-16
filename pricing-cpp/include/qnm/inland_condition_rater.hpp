// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland condition inputs as supplied by the quoting front ends.
struct InlandConditionInput {
    std::string condition_no{};
    std::string inland_ref{};
    int priority{};
    bool lien_flag{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string settlement_date{};
    std::string country_code{};
    std::string status_code{};
    std::string expiry_date{};
    std::string remarks{};
};

/// InlandConditionRater loads inland condition when the vessel changes flag.
class InlandConditionRater {
public:
    explicit InlandConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandConditionInput& in) const;
    double rateBrokerageByClass(const InlandConditionInput& in) const;
    double rateSurchargeByClass(const InlandConditionInput& in) const;
    double rateLoading(const InlandConditionInput& in) const;
    double rateDiscountByClass(const InlandConditionInput& in) const;
    double rateLoadingByAge(const InlandConditionInput& in) const;
    double rateLevyByAge(const InlandConditionInput& in) const;
    double rateReserveByRoute(const InlandConditionInput& in) const;
    double rateLevy(const InlandConditionInput& in) const;
    std::vector<std::string> validate(const InlandConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
