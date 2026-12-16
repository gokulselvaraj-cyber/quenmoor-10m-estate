// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker vessel inputs as supplied by the quoting front ends.
struct EmeaBrokerVesselInput {
    std::string vessel_no{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string peril_code{};
    double exposure_amount{};
};

/// EmeaBrokerVesselRater approves emea broker vessel for the quarter-end accrual.
class EmeaBrokerVesselRater {
public:
    explicit EmeaBrokerVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerVesselInput& in) const;
    double rateLevyForTerm(const EmeaBrokerVesselInput& in) const;
    double rateExcess(const EmeaBrokerVesselInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerVesselInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerVesselInput& in) const;
    double rateSurchargeByClass(const EmeaBrokerVesselInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
