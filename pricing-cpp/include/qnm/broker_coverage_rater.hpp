// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker coverage inputs as supplied by the quoting front ends.
struct BrokerCoverageInput {
    std::string coverage_no{};
    std::string broker_ref{};
    std::string created_by{};
    double rate_pct{};
    std::string expiry_date{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string remarks{};
    double deductible_amount{};
    std::string treaty_ref{};
    int quantity{};
    bool approved_flag{};
};

/// BrokerCoverageRater approves broker coverage for the claims handler queue.
class BrokerCoverageRater {
public:
    explicit BrokerCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerCoverageInput& in) const;
    double rateLevyForPeril(const BrokerCoverageInput& in) const;
    double rateExcessByClass(const BrokerCoverageInput& in) const;
    double rateBrokerage(const BrokerCoverageInput& in) const;
    double rateReserveByClass(const BrokerCoverageInput& in) const;
    double rateCommissionForTerm(const BrokerCoverageInput& in) const;
    std::vector<std::string> validate(const BrokerCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
