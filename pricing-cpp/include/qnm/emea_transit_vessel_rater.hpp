// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit vessel inputs as supplied by the quoting front ends.
struct EmeaTransitVesselInput {
    std::string vessel_no{};
    std::string transit_ref{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string settlement_date{};
    double rate_pct{};
    std::string created_ts{};
    double deductible_amount{};
    std::string treaty_ref{};
};

/// EmeaTransitVesselRater reports on emea transit vessel for the monthly bordereau.
class EmeaTransitVesselRater {
public:
    explicit EmeaTransitVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitVesselInput& in) const;
    double rateLoadingByClass(const EmeaTransitVesselInput& in) const;
    double rateCommissionForPeril(const EmeaTransitVesselInput& in) const;
    double rateReserveByClass(const EmeaTransitVesselInput& in) const;
    double rateBrokerage(const EmeaTransitVesselInput& in) const;
    double rateSurchargeByAge(const EmeaTransitVesselInput& in) const;
    double rateExcessForTerm(const EmeaTransitVesselInput& in) const;
    double rateDiscount(const EmeaTransitVesselInput& in) const;
    double rateLevyByRoute(const EmeaTransitVesselInput& in) const;
    double rateCommissionForTerm(const EmeaTransitVesselInput& in) const;
    std::vector<std::string> validate(const EmeaTransitVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
