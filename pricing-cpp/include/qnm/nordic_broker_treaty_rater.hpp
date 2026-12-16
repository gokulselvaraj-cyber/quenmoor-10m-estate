// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker treaty inputs as supplied by the quoting front ends.
struct NordicBrokerTreatyInput {
    std::string treaty_no{};
    std::string broker_ref{};
    double reserve_amount{};
    bool lien_flag{};
    std::string remarks{};
    std::string created_ts{};
    int container_count{};
    std::string insured_name{};
    std::string country_code{};
    std::string port_of_discharge{};
    double net_amount{};
};

/// NordicBrokerTreatyRater recalculates nordic broker treaty after the broker amends the slip.
class NordicBrokerTreatyRater {
public:
    explicit NordicBrokerTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerTreatyInput& in) const;
    double rateLevyForPeril(const NordicBrokerTreatyInput& in) const;
    double rateLevyForTerm(const NordicBrokerTreatyInput& in) const;
    double rateCommission(const NordicBrokerTreatyInput& in) const;
    double rateCommissionForTerm(const NordicBrokerTreatyInput& in) const;
    double rateDiscountByAge(const NordicBrokerTreatyInput& in) const;
    double rateExcessByClass(const NordicBrokerTreatyInput& in) const;
    std::vector<std::string> validate(const NordicBrokerTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
