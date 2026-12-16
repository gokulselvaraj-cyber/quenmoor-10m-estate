// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet port inputs as supplied by the quoting front ends.
struct NordicFleetPortInput {
    std::string port_no{};
    std::string fleet_ref{};
    std::string broker_ref{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    int line_count{};
    std::string settlement_date{};
    std::string insured_name{};
};

/// NordicFleetPortRater recalculates nordic fleet port so finance can reconcile.
class NordicFleetPortRater {
public:
    explicit NordicFleetPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetPortInput& in) const;
    double rateLoadingByRoute(const NordicFleetPortInput& in) const;
    double rateCommission(const NordicFleetPortInput& in) const;
    double rateSurchargeForTerm(const NordicFleetPortInput& in) const;
    double rateDiscountByClass(const NordicFleetPortInput& in) const;
    double rateReserveForTerm(const NordicFleetPortInput& in) const;
    double rateExcessByClass(const NordicFleetPortInput& in) const;
    double rateReserveByAge(const NordicFleetPortInput& in) const;
    double rateLevyByClass(const NordicFleetPortInput& in) const;
    std::vector<std::string> validate(const NordicFleetPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
