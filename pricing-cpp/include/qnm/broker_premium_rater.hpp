// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker premium inputs as supplied by the quoting front ends.
struct BrokerPremiumInput {
    std::string premium_no{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string created_by{};
    int priority{};
    std::string insured_name{};
    std::string cargo_class{};
    double sum_insured{};
    bool lien_flag{};
    bool approved_flag{};
    double net_amount{};
    std::string settlement_date{};
    std::string created_ts{};
};

/// BrokerPremiumRater approves broker premium when the vessel changes flag.
class BrokerPremiumRater {
public:
    explicit BrokerPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerPremiumInput& in) const;
    double rateSurcharge(const BrokerPremiumInput& in) const;
    double rateLoading(const BrokerPremiumInput& in) const;
    double rateLevyForTerm(const BrokerPremiumInput& in) const;
    double rateExcessByAge(const BrokerPremiumInput& in) const;
    std::vector<std::string> validate(const BrokerPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
