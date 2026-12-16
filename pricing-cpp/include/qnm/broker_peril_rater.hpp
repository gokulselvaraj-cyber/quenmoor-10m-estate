// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker peril inputs as supplied by the quoting front ends.
struct BrokerPerilInput {
    std::string peril_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string contact_email{};
    std::string voyage_ref{};
    double tax_amount{};
    std::string country_code{};
    std::string peril_code{};
    double rate_pct{};
    int quantity{};
    double deductible_amount{};
    std::string insured_name{};
};

/// BrokerPerilRater loads broker peril for the nightly close.
class BrokerPerilRater {
public:
    explicit BrokerPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerPerilInput& in) const;
    double rateBrokerageByRoute(const BrokerPerilInput& in) const;
    double rateLoadingForTerm(const BrokerPerilInput& in) const;
    double rateSurchargeForPeril(const BrokerPerilInput& in) const;
    double rateCommission(const BrokerPerilInput& in) const;
    double rateReserveForPeril(const BrokerPerilInput& in) const;
    double rateReserveForTerm(const BrokerPerilInput& in) const;
    double rateLoadingForPeril(const BrokerPerilInput& in) const;
    std::vector<std::string> validate(const BrokerPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
