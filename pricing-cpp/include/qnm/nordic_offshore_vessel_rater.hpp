// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore vessel inputs as supplied by the quoting front ends.
struct NordicOffshoreVesselInput {
    std::string vessel_no{};
    std::string offshore_ref{};
    std::string broker_ref{};
    std::string created_by{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string insured_name{};
    double reserve_amount{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string remarks{};
};

/// NordicOffshoreVesselRater reverses nordic offshore vessel for the claims handler queue.
class NordicOffshoreVesselRater {
public:
    explicit NordicOffshoreVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreVesselInput& in) const;
    double rateLoadingByClass(const NordicOffshoreVesselInput& in) const;
    double rateLevyByClass(const NordicOffshoreVesselInput& in) const;
    double rateReserve(const NordicOffshoreVesselInput& in) const;
    double rateLevyForPeril(const NordicOffshoreVesselInput& in) const;
    double rateExcessForPeril(const NordicOffshoreVesselInput& in) const;
    double rateReserveByClass(const NordicOffshoreVesselInput& in) const;
    double rateReserveForPeril(const NordicOffshoreVesselInput& in) const;
    double rateLevyByAge(const NordicOffshoreVesselInput& in) const;
    double rateBrokerageByClass(const NordicOffshoreVesselInput& in) const;
    double rateBrokerageByRoute(const NordicOffshoreVesselInput& in) const;
    double rateReserveByAge(const NordicOffshoreVesselInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreVesselInput& in) const;
    double rateExcess(const NordicOffshoreVesselInput& in) const;
    double rateCommission(const NordicOffshoreVesselInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
