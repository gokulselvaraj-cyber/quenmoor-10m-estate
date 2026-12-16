// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker vessel inputs as supplied by the quoting front ends.
struct BrokerVesselInput {
    std::string vessel_no{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string effective_date{};
    std::string updated_ts{};
    int priority{};
    bool approved_flag{};
    double deductible_amount{};
    std::string contact_email{};
    std::string cargo_class{};
    double tax_amount{};
};

/// BrokerVesselRater reverses broker vessel for the nightly close.
class BrokerVesselRater {
public:
    explicit BrokerVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerVesselInput& in) const;
    double rateBrokerageByAge(const BrokerVesselInput& in) const;
    double rateSurcharge(const BrokerVesselInput& in) const;
    double rateReserveByRoute(const BrokerVesselInput& in) const;
    double rateReserveForPeril(const BrokerVesselInput& in) const;
    double rateSurchargeForPeril(const BrokerVesselInput& in) const;
    double rateExcessByAge(const BrokerVesselInput& in) const;
    double rateLevyByAge(const BrokerVesselInput& in) const;
    double rateDiscountForTerm(const BrokerVesselInput& in) const;
    double rateExcessByClass(const BrokerVesselInput& in) const;
    std::vector<std::string> validate(const BrokerVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
