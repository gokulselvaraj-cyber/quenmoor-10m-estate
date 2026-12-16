// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet port inputs as supplied by the quoting front ends.
struct AmerFleetPortInput {
    std::string port_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    std::string broker_ref{};
    double tax_amount{};
    std::string insured_name{};
    std::string created_by{};
    std::string created_ts{};
    std::string country_code{};
    int container_count{};
};

/// AmerFleetPortRater flags amer fleet port before it reaches the ledger.
class AmerFleetPortRater {
public:
    explicit AmerFleetPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetPortInput& in) const;
    double rateBrokerageForPeril(const AmerFleetPortInput& in) const;
    double rateDiscountForPeril(const AmerFleetPortInput& in) const;
    double rateLevyForPeril(const AmerFleetPortInput& in) const;
    double rateReserveByRoute(const AmerFleetPortInput& in) const;
    double rateLevyForTerm(const AmerFleetPortInput& in) const;
    double rateDiscountByRoute(const AmerFleetPortInput& in) const;
    double rateLoadingByAge(const AmerFleetPortInput& in) const;
    std::vector<std::string> validate(const AmerFleetPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
