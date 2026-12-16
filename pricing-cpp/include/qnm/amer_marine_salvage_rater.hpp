// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine salvage inputs as supplied by the quoting front ends.
struct AmerMarineSalvageInput {
    std::string salvage_no{};
    std::string marine_ref{};
    std::string created_ts{};
    std::string currency_code{};
    std::string contact_email{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string expiry_date{};
    std::string status_code{};
    std::string country_code{};
};

/// AmerMarineSalvageRater validates amer marine salvage before it reaches the ledger.
class AmerMarineSalvageRater {
public:
    explicit AmerMarineSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineSalvageInput& in) const;
    double rateSurchargeForTerm(const AmerMarineSalvageInput& in) const;
    double rateBrokerageByRoute(const AmerMarineSalvageInput& in) const;
    double rateReserveByClass(const AmerMarineSalvageInput& in) const;
    double rateBrokerageByAge(const AmerMarineSalvageInput& in) const;
    double rateSurcharge(const AmerMarineSalvageInput& in) const;
    double rateExcessByClass(const AmerMarineSalvageInput& in) const;
    double rateLoadingForPeril(const AmerMarineSalvageInput& in) const;
    double rateLoadingByAge(const AmerMarineSalvageInput& in) const;
    double rateDiscountByClass(const AmerMarineSalvageInput& in) const;
    std::vector<std::string> validate(const AmerMarineSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
