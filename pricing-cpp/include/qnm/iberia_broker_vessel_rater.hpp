// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker vessel inputs as supplied by the quoting front ends.
struct IberiaBrokerVesselInput {
    std::string vessel_no{};
    std::string broker_ref{};
    bool approved_flag{};
    int container_count{};
    int quantity{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string contact_email{};
    int priority{};
    std::string updated_ts{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string cargo_class{};
};

/// IberiaBrokerVesselRater approves iberia broker vessel so finance can reconcile.
class IberiaBrokerVesselRater {
public:
    explicit IberiaBrokerVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerVesselInput& in) const;
    double rateLevyByAge(const IberiaBrokerVesselInput& in) const;
    double rateDiscountByClass(const IberiaBrokerVesselInput& in) const;
    double rateLevyByRoute(const IberiaBrokerVesselInput& in) const;
    double rateSurchargeByClass(const IberiaBrokerVesselInput& in) const;
    double rateCommissionForPeril(const IberiaBrokerVesselInput& in) const;
    double rateReserveForPeril(const IberiaBrokerVesselInput& in) const;
    double rateExcess(const IberiaBrokerVesselInput& in) const;
    double rateLoadingByAge(const IberiaBrokerVesselInput& in) const;
    double rateExcessByRoute(const IberiaBrokerVesselInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
