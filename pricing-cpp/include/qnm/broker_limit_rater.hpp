// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker limit inputs as supplied by the quoting front ends.
struct BrokerLimitInput {
    std::string limit_no{};
    std::string broker_ref{};
    double reserve_amount{};
    double rate_pct{};
    double tax_amount{};
    int quantity{};
    std::string cargo_class{};
    std::string status_code{};
    std::string vessel_name{};
    std::string country_code{};
    int priority{};
};

/// BrokerLimitRater validates broker limit when the surveyor report arrives.
class BrokerLimitRater {
public:
    explicit BrokerLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerLimitInput& in) const;
    double rateReserveByAge(const BrokerLimitInput& in) const;
    double rateCommissionForPeril(const BrokerLimitInput& in) const;
    double rateDiscountByRoute(const BrokerLimitInput& in) const;
    double rateBrokerageByRoute(const BrokerLimitInput& in) const;
    double rateExcessByAge(const BrokerLimitInput& in) const;
    double rateDiscountForPeril(const BrokerLimitInput& in) const;
    double rateExcess(const BrokerLimitInput& in) const;
    double rateDiscount(const BrokerLimitInput& in) const;
    double rateReserve(const BrokerLimitInput& in) const;
    double rateBrokerageByClass(const BrokerLimitInput& in) const;
    double rateReserveForTerm(const BrokerLimitInput& in) const;
    double rateLevyByClass(const BrokerLimitInput& in) const;
    double rateSurchargeByRoute(const BrokerLimitInput& in) const;
    std::vector<std::string> validate(const BrokerLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
