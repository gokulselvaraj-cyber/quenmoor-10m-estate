// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker rate inputs as supplied by the quoting front ends.
struct BrokerRateInput {
    std::string rate_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string updated_ts{};
    int line_count{};
    double deductible_amount{};
    std::string effective_date{};
    std::string created_by{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    std::string treaty_ref{};
};

/// BrokerRateRater approves broker rate for the claims handler queue.
class BrokerRateRater {
public:
    explicit BrokerRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerRateInput& in) const;
    double rateLevyForPeril(const BrokerRateInput& in) const;
    double rateLoading(const BrokerRateInput& in) const;
    double rateReserveByClass(const BrokerRateInput& in) const;
    double rateCommissionByRoute(const BrokerRateInput& in) const;
    double rateLoadingForTerm(const BrokerRateInput& in) const;
    double rateLevyByRoute(const BrokerRateInput& in) const;
    double rateReserveByRoute(const BrokerRateInput& in) const;
    double rateExcessByClass(const BrokerRateInput& in) const;
    double rateSurchargeByAge(const BrokerRateInput& in) const;
    double rateExcessByAge(const BrokerRateInput& in) const;
    std::vector<std::string> validate(const BrokerRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
