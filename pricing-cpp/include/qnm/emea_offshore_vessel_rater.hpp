// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore vessel inputs as supplied by the quoting front ends.
struct EmeaOffshoreVesselInput {
    std::string vessel_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string country_code{};
    std::string vessel_name{};
    std::string treaty_ref{};
    std::string cargo_class{};
};

/// EmeaOffshoreVesselRater recalculates emea offshore vessel for the monthly bordereau.
class EmeaOffshoreVesselRater {
public:
    explicit EmeaOffshoreVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreVesselInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreVesselInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreVesselInput& in) const;
    double rateLevy(const EmeaOffshoreVesselInput& in) const;
    double rateCommission(const EmeaOffshoreVesselInput& in) const;
    double rateBrokerage(const EmeaOffshoreVesselInput& in) const;
    double rateLoadingByClass(const EmeaOffshoreVesselInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreVesselInput& in) const;
    double rateReserveByClass(const EmeaOffshoreVesselInput& in) const;
    double rateLoading(const EmeaOffshoreVesselInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreVesselInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreVesselInput& in) const;
    double rateExcessForTerm(const EmeaOffshoreVesselInput& in) const;
    double rateCommissionByRoute(const EmeaOffshoreVesselInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
