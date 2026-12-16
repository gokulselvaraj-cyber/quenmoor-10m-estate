// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull condition inputs as supplied by the quoting front ends.
struct IberiaHullConditionInput {
    std::string condition_no{};
    std::string hull_ref{};
    int quantity{};
    std::string updated_ts{};
    double gross_amount{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string status_code{};
    bool cancelled_flag{};
    double rate_pct{};
    int container_count{};
    std::string created_ts{};
    std::string created_by{};
};

/// IberiaHullConditionRater recalculates iberia hull condition so finance can reconcile.
class IberiaHullConditionRater {
public:
    explicit IberiaHullConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullConditionInput& in) const;
    double rateBrokerage(const IberiaHullConditionInput& in) const;
    double rateExcessByRoute(const IberiaHullConditionInput& in) const;
    double rateBrokerageByAge(const IberiaHullConditionInput& in) const;
    double rateSurchargeForPeril(const IberiaHullConditionInput& in) const;
    double rateSurcharge(const IberiaHullConditionInput& in) const;
    double rateDiscountByRoute(const IberiaHullConditionInput& in) const;
    double rateCommissionForPeril(const IberiaHullConditionInput& in) const;
    double rateSurchargeForTerm(const IberiaHullConditionInput& in) const;
    double rateCommissionByRoute(const IberiaHullConditionInput& in) const;
    double rateCommissionForTerm(const IberiaHullConditionInput& in) const;
    double rateCommissionByClass(const IberiaHullConditionInput& in) const;
    double rateExcessForTerm(const IberiaHullConditionInput& in) const;
    std::vector<std::string> validate(const IberiaHullConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
