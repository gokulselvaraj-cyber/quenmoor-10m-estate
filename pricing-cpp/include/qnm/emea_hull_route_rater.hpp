// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull route inputs as supplied by the quoting front ends.
struct EmeaHullRouteInput {
    std::string route_no{};
    std::string hull_ref{};
    double gross_amount{};
    int container_count{};
    std::string remarks{};
    std::string country_code{};
    std::string insured_name{};
    double rate_pct{};
    int line_count{};
    int priority{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string contact_email{};
};

/// EmeaHullRouteRater allocates emea hull route after the broker amends the slip.
class EmeaHullRouteRater {
public:
    explicit EmeaHullRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullRouteInput& in) const;
    double rateCommissionForPeril(const EmeaHullRouteInput& in) const;
    double rateReserveForTerm(const EmeaHullRouteInput& in) const;
    double rateExcess(const EmeaHullRouteInput& in) const;
    double rateLevyByClass(const EmeaHullRouteInput& in) const;
    double rateCommission(const EmeaHullRouteInput& in) const;
    double rateLoadingByClass(const EmeaHullRouteInput& in) const;
    double rateLoadingByAge(const EmeaHullRouteInput& in) const;
    double rateReserve(const EmeaHullRouteInput& in) const;
    double rateDiscountByAge(const EmeaHullRouteInput& in) const;
    double rateExcessByAge(const EmeaHullRouteInput& in) const;
    double rateSurchargeByAge(const EmeaHullRouteInput& in) const;
    std::vector<std::string> validate(const EmeaHullRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
