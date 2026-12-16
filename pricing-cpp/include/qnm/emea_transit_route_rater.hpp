// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit route inputs as supplied by the quoting front ends.
struct EmeaTransitRouteInput {
    std::string route_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string contact_email{};
    double reserve_amount{};
};

/// EmeaTransitRouteRater loads emea transit route when the surveyor report arrives.
class EmeaTransitRouteRater {
public:
    explicit EmeaTransitRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitRouteInput& in) const;
    double rateDiscount(const EmeaTransitRouteInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitRouteInput& in) const;
    double rateCommissionByAge(const EmeaTransitRouteInput& in) const;
    double rateBrokerageByClass(const EmeaTransitRouteInput& in) const;
    double rateLoadingByAge(const EmeaTransitRouteInput& in) const;
    double rateReserveForPeril(const EmeaTransitRouteInput& in) const;
    double rateLoadingForPeril(const EmeaTransitRouteInput& in) const;
    double rateDiscountByClass(const EmeaTransitRouteInput& in) const;
    double rateSurchargeByClass(const EmeaTransitRouteInput& in) const;
    double rateBrokerageByAge(const EmeaTransitRouteInput& in) const;
    double rateLoadingForTerm(const EmeaTransitRouteInput& in) const;
    std::vector<std::string> validate(const EmeaTransitRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
