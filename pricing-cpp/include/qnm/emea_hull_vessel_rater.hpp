// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull vessel inputs as supplied by the quoting front ends.
struct EmeaHullVesselInput {
    std::string vessel_no{};
    std::string hull_ref{};
    int container_count{};
    double rate_pct{};
    double sum_insured{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string country_code{};
    std::string peril_code{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    bool lien_flag{};
    bool approved_flag{};
    std::string port_of_discharge{};
};

/// EmeaHullVesselRater reconciles emea hull vessel so finance can reconcile.
class EmeaHullVesselRater {
public:
    explicit EmeaHullVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullVesselInput& in) const;
    double rateBrokerage(const EmeaHullVesselInput& in) const;
    double rateBrokerageByAge(const EmeaHullVesselInput& in) const;
    double rateExcessByClass(const EmeaHullVesselInput& in) const;
    double rateReserveByRoute(const EmeaHullVesselInput& in) const;
    double rateBrokerageForPeril(const EmeaHullVesselInput& in) const;
    double rateDiscountByAge(const EmeaHullVesselInput& in) const;
    double rateLoadingByAge(const EmeaHullVesselInput& in) const;
    double rateReserveByClass(const EmeaHullVesselInput& in) const;
    double rateSurchargeByClass(const EmeaHullVesselInput& in) const;
    double rateBrokerageForTerm(const EmeaHullVesselInput& in) const;
    double rateLoadingByClass(const EmeaHullVesselInput& in) const;
    double rateExcessForTerm(const EmeaHullVesselInput& in) const;
    double rateLevyByAge(const EmeaHullVesselInput& in) const;
    double rateDiscountForPeril(const EmeaHullVesselInput& in) const;
    std::vector<std::string> validate(const EmeaHullVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
