// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit vessel inputs as supplied by the quoting front ends.
struct TransitVesselInput {
    std::string vessel_no{};
    std::string transit_ref{};
    std::string effective_date{};
    std::string country_code{};
    std::string peril_code{};
    double reserve_amount{};
    std::string contact_email{};
    std::string created_ts{};
    bool cancelled_flag{};
};

/// TransitVesselRater extracts transit vessel for the monthly bordereau.
class TransitVesselRater {
public:
    explicit TransitVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitVesselInput& in) const;
    double rateLevyByClass(const TransitVesselInput& in) const;
    double rateSurchargeForPeril(const TransitVesselInput& in) const;
    double rateLoadingByAge(const TransitVesselInput& in) const;
    double rateReserveByAge(const TransitVesselInput& in) const;
    double rateLevyByRoute(const TransitVesselInput& in) const;
    double rateLoadingForPeril(const TransitVesselInput& in) const;
    double rateCommissionByAge(const TransitVesselInput& in) const;
    double rateDiscountForTerm(const TransitVesselInput& in) const;
    double rateExcessForTerm(const TransitVesselInput& in) const;
    double rateDiscountByAge(const TransitVesselInput& in) const;
    double rateBrokerage(const TransitVesselInput& in) const;
    double rateCommission(const TransitVesselInput& in) const;
    double rateBrokerageForPeril(const TransitVesselInput& in) const;
    double rateExcessByAge(const TransitVesselInput& in) const;
    std::vector<std::string> validate(const TransitVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
