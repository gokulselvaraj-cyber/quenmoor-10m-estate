// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland route inputs as supplied by the quoting front ends.
struct EmeaInlandRouteInput {
    std::string route_no{};
    std::string inland_ref{};
    int priority{};
    bool approved_flag{};
    std::string contact_email{};
    std::string effective_date{};
    std::string insured_name{};
    std::string status_code{};
    std::string vessel_name{};
    std::string broker_ref{};
    double reserve_amount{};
    double sum_insured{};
    bool lien_flag{};
};

/// EmeaInlandRouteRater enriches emea inland route so finance can reconcile.
class EmeaInlandRouteRater {
public:
    explicit EmeaInlandRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandRouteInput& in) const;
    double rateExcessForPeril(const EmeaInlandRouteInput& in) const;
    double rateLevyForTerm(const EmeaInlandRouteInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandRouteInput& in) const;
    double rateDiscountForPeril(const EmeaInlandRouteInput& in) const;
    double rateExcess(const EmeaInlandRouteInput& in) const;
    double rateLoadingByClass(const EmeaInlandRouteInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandRouteInput& in) const;
    std::vector<std::string> validate(const EmeaInlandRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
