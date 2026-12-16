// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet lineslip inputs as supplied by the quoting front ends.
struct IberiaFleetLineslipInput {
    std::string lineslip_no{};
    std::string fleet_ref{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string broker_ref{};
    int container_count{};
    std::string settlement_date{};
    std::string insured_name{};
};

/// IberiaFleetLineslipRater reverses iberia fleet lineslip before it reaches the ledger.
class IberiaFleetLineslipRater {
public:
    explicit IberiaFleetLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetLineslipInput& in) const;
    double rateLoadingForPeril(const IberiaFleetLineslipInput& in) const;
    double rateCommissionByAge(const IberiaFleetLineslipInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetLineslipInput& in) const;
    double rateExcessByAge(const IberiaFleetLineslipInput& in) const;
    double rateCommission(const IberiaFleetLineslipInput& in) const;
    double rateLoadingByRoute(const IberiaFleetLineslipInput& in) const;
    double rateLoadingByClass(const IberiaFleetLineslipInput& in) const;
    double rateLevyByClass(const IberiaFleetLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaFleetLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
