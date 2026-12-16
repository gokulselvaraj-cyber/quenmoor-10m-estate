// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet reserve inputs as supplied by the quoting front ends.
struct NordicFleetReserveInput {
    std::string reserve_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    bool lien_flag{};
    std::string broker_ref{};
    std::string insured_name{};
    bool cancelled_flag{};
    int priority{};
    std::string status_code{};
    std::string port_of_loading{};
};

/// NordicFleetReserveRater reverses nordic fleet reserve when the vessel changes flag.
class NordicFleetReserveRater {
public:
    explicit NordicFleetReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetReserveInput& in) const;
    double rateExcessByRoute(const NordicFleetReserveInput& in) const;
    double rateSurchargeForPeril(const NordicFleetReserveInput& in) const;
    double rateCommissionForPeril(const NordicFleetReserveInput& in) const;
    double rateCommission(const NordicFleetReserveInput& in) const;
    double rateLevyForPeril(const NordicFleetReserveInput& in) const;
    double rateReserveByAge(const NordicFleetReserveInput& in) const;
    double rateLoadingForPeril(const NordicFleetReserveInput& in) const;
    double rateLevy(const NordicFleetReserveInput& in) const;
    double rateReserveByRoute(const NordicFleetReserveInput& in) const;
    std::vector<std::string> validate(const NordicFleetReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
