// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland vessel inputs as supplied by the quoting front ends.
struct EmeaInlandVesselInput {
    std::string vessel_no{};
    std::string inland_ref{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string insured_name{};
    double tax_amount{};
    double rate_pct{};
    std::string expiry_date{};
    std::string updated_ts{};
    int quantity{};
    double net_amount{};
    bool approved_flag{};
};

/// EmeaInlandVesselRater allocates emea inland vessel for the claims handler queue.
class EmeaInlandVesselRater {
public:
    explicit EmeaInlandVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandVesselInput& in) const;
    double rateLoadingByRoute(const EmeaInlandVesselInput& in) const;
    double rateExcessForPeril(const EmeaInlandVesselInput& in) const;
    double rateExcessByRoute(const EmeaInlandVesselInput& in) const;
    double rateDiscountForTerm(const EmeaInlandVesselInput& in) const;
    double rateSurchargeByAge(const EmeaInlandVesselInput& in) const;
    double rateDiscount(const EmeaInlandVesselInput& in) const;
    double rateReserveByRoute(const EmeaInlandVesselInput& in) const;
    std::vector<std::string> validate(const EmeaInlandVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
