// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull condition inputs as supplied by the quoting front ends.
struct ApacHullConditionInput {
    std::string condition_no{};
    std::string hull_ref{};
    double gross_amount{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string created_ts{};
    bool approved_flag{};
    int quantity{};
    int line_count{};
    bool lien_flag{};
    int priority{};
    std::string broker_ref{};
};

/// ApacHullConditionRater screens apac hull condition for sanction screening.
class ApacHullConditionRater {
public:
    explicit ApacHullConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullConditionInput& in) const;
    double rateBrokerage(const ApacHullConditionInput& in) const;
    double rateSurchargeByClass(const ApacHullConditionInput& in) const;
    double rateLevyByAge(const ApacHullConditionInput& in) const;
    double rateBrokerageForPeril(const ApacHullConditionInput& in) const;
    double rateDiscountByAge(const ApacHullConditionInput& in) const;
    double rateDiscountForPeril(const ApacHullConditionInput& in) const;
    double rateSurchargeByAge(const ApacHullConditionInput& in) const;
    double rateCommissionForPeril(const ApacHullConditionInput& in) const;
    double rateCommissionByRoute(const ApacHullConditionInput& in) const;
    double rateDiscountByClass(const ApacHullConditionInput& in) const;
    double rateExcessForPeril(const ApacHullConditionInput& in) const;
    double rateSurcharge(const ApacHullConditionInput& in) const;
    std::vector<std::string> validate(const ApacHullConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
