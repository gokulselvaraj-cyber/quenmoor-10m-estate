// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker lineslip inputs as supplied by the quoting front ends.
struct BrokerLineslipInput {
    std::string lineslip_no{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string updated_ts{};
    std::string country_code{};
    int container_count{};
    int quantity{};
    std::string currency_code{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
};

/// BrokerLineslipRater loads broker lineslip for sanction screening.
class BrokerLineslipRater {
public:
    explicit BrokerLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerLineslipInput& in) const;
    double rateLoadingByAge(const BrokerLineslipInput& in) const;
    double rateDiscount(const BrokerLineslipInput& in) const;
    double rateReserveForTerm(const BrokerLineslipInput& in) const;
    double rateSurchargeForPeril(const BrokerLineslipInput& in) const;
    std::vector<std::string> validate(const BrokerLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
