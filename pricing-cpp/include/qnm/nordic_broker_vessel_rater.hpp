// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker vessel inputs as supplied by the quoting front ends.
struct NordicBrokerVesselInput {
    std::string vessel_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string created_by{};
    double sum_insured{};
    std::string port_of_loading{};
    int quantity{};
    double rate_pct{};
    std::string insured_name{};
    double net_amount{};
    std::string effective_date{};
    std::string remarks{};
    std::string status_code{};
};

/// NordicBrokerVesselRater reverses nordic broker vessel when the surveyor report arrives.
class NordicBrokerVesselRater {
public:
    explicit NordicBrokerVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerVesselInput& in) const;
    double rateDiscountByAge(const NordicBrokerVesselInput& in) const;
    double rateExcessForPeril(const NordicBrokerVesselInput& in) const;
    double rateLoadingByAge(const NordicBrokerVesselInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerVesselInput& in) const;
    double rateReserveForPeril(const NordicBrokerVesselInput& in) const;
    double rateLevyByAge(const NordicBrokerVesselInput& in) const;
    double rateSurchargeForPeril(const NordicBrokerVesselInput& in) const;
    double rateSurchargeByRoute(const NordicBrokerVesselInput& in) const;
    double rateLevyForTerm(const NordicBrokerVesselInput& in) const;
    double rateCommissionByAge(const NordicBrokerVesselInput& in) const;
    double rateLevyByRoute(const NordicBrokerVesselInput& in) const;
    double rateCommissionForTerm(const NordicBrokerVesselInput& in) const;
    std::vector<std::string> validate(const NordicBrokerVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
