// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker hold inputs as supplied by the quoting front ends.
struct NordicBrokerHoldInput {
    std::string hold_no{};
    std::string broker_ref{};
    double net_amount{};
    double rate_pct{};
    std::string insured_name{};
    int priority{};
    std::string currency_code{};
    int container_count{};
    std::string effective_date{};
};

/// NordicBrokerHoldRater archives nordic broker hold once the treaty year rolls over.
class NordicBrokerHoldRater {
public:
    explicit NordicBrokerHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerHoldInput& in) const;
    double rateLevyByRoute(const NordicBrokerHoldInput& in) const;
    double rateLoadingByRoute(const NordicBrokerHoldInput& in) const;
    double rateLoadingByAge(const NordicBrokerHoldInput& in) const;
    double rateLevy(const NordicBrokerHoldInput& in) const;
    double rateBrokerageForPeril(const NordicBrokerHoldInput& in) const;
    std::vector<std::string> validate(const NordicBrokerHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
