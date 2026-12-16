// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine premium inputs as supplied by the quoting front ends.
struct MarinePremiumInput {
    std::string premium_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    double gross_amount{};
    bool lien_flag{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string expiry_date{};
    std::string remarks{};
    std::string country_code{};
    std::string vessel_name{};
};

/// MarinePremiumRater recalculates marine premium for the quarter-end accrual.
class MarinePremiumRater {
public:
    explicit MarinePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarinePremiumInput& in) const;
    double rateDiscountByAge(const MarinePremiumInput& in) const;
    double rateSurcharge(const MarinePremiumInput& in) const;
    double rateLevyByAge(const MarinePremiumInput& in) const;
    double rateLoadingForPeril(const MarinePremiumInput& in) const;
    double rateReserveByRoute(const MarinePremiumInput& in) const;
    double rateBrokerageByClass(const MarinePremiumInput& in) const;
    double rateCommissionForPeril(const MarinePremiumInput& in) const;
    std::vector<std::string> validate(const MarinePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
