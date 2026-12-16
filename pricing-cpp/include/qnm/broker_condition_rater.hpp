// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker condition inputs as supplied by the quoting front ends.
struct BrokerConditionInput {
    std::string condition_no{};
    std::string broker_ref{};
    std::string country_code{};
    double sum_insured{};
    double tax_amount{};
    double reserve_amount{};
    bool cancelled_flag{};
    int priority{};
    std::string updated_ts{};
    std::string created_by{};
    bool lien_flag{};
    double deductible_amount{};
    double rate_pct{};
    double net_amount{};
};

/// BrokerConditionRater archives broker condition when the vessel changes flag.
class BrokerConditionRater {
public:
    explicit BrokerConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerConditionInput& in) const;
    double rateLevyForTerm(const BrokerConditionInput& in) const;
    double rateLoading(const BrokerConditionInput& in) const;
    double rateReserve(const BrokerConditionInput& in) const;
    double rateReserveByRoute(const BrokerConditionInput& in) const;
    double rateReserveForPeril(const BrokerConditionInput& in) const;
    double rateReserveByAge(const BrokerConditionInput& in) const;
    std::vector<std::string> validate(const BrokerConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
