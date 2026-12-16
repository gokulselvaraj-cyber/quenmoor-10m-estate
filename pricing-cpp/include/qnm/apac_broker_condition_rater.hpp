// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker condition inputs as supplied by the quoting front ends.
struct ApacBrokerConditionInput {
    std::string condition_no{};
    std::string broker_ref{};
    double sum_insured{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string created_ts{};
    int quantity{};
    std::string settlement_date{};
    int priority{};
    double net_amount{};
    std::string updated_ts{};
    std::string created_by{};
    std::string currency_code{};
    std::string port_of_loading{};
};

/// ApacBrokerConditionRater screens apac broker condition for the quarter-end accrual.
class ApacBrokerConditionRater {
public:
    explicit ApacBrokerConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerConditionInput& in) const;
    double rateDiscount(const ApacBrokerConditionInput& in) const;
    double rateLoadingByClass(const ApacBrokerConditionInput& in) const;
    double rateExcessByClass(const ApacBrokerConditionInput& in) const;
    double rateBrokerageForTerm(const ApacBrokerConditionInput& in) const;
    double rateLevyByRoute(const ApacBrokerConditionInput& in) const;
    double rateExcessByRoute(const ApacBrokerConditionInput& in) const;
    double rateSurchargeByAge(const ApacBrokerConditionInput& in) const;
    double rateReserveByRoute(const ApacBrokerConditionInput& in) const;
    std::vector<std::string> validate(const ApacBrokerConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
