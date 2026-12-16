// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet premium inputs as supplied by the quoting front ends.
struct FleetPremiumInput {
    std::string premium_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    std::string remarks{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string vessel_name{};
    double sum_insured{};
    std::string created_by{};
    std::string cargo_class{};
    std::string currency_code{};
    double rate_pct{};
};

/// FleetPremiumRater reports on fleet premium when the surveyor report arrives.
class FleetPremiumRater {
public:
    explicit FleetPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetPremiumInput& in) const;
    double rateSurcharge(const FleetPremiumInput& in) const;
    double rateSurchargeForPeril(const FleetPremiumInput& in) const;
    double rateDiscount(const FleetPremiumInput& in) const;
    double rateCommissionForPeril(const FleetPremiumInput& in) const;
    double rateLoading(const FleetPremiumInput& in) const;
    std::vector<std::string> validate(const FleetPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
