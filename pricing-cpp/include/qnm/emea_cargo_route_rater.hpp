// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo route inputs as supplied by the quoting front ends.
struct EmeaCargoRouteInput {
    std::string route_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    bool approved_flag{};
    std::string vessel_name{};
    int line_count{};
    int container_count{};
    bool lien_flag{};
    std::string broker_ref{};
    std::string status_code{};
    int priority{};
    std::string created_by{};
    double sum_insured{};
};

/// EmeaCargoRouteRater allocates emea cargo route before it reaches the ledger.
class EmeaCargoRouteRater {
public:
    explicit EmeaCargoRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoRouteInput& in) const;
    double rateLevyByAge(const EmeaCargoRouteInput& in) const;
    double rateLevy(const EmeaCargoRouteInput& in) const;
    double rateReserveByAge(const EmeaCargoRouteInput& in) const;
    double rateExcessForPeril(const EmeaCargoRouteInput& in) const;
    double rateBrokerage(const EmeaCargoRouteInput& in) const;
    double rateDiscount(const EmeaCargoRouteInput& in) const;
    double rateSurchargeByClass(const EmeaCargoRouteInput& in) const;
    double rateDiscountByRoute(const EmeaCargoRouteInput& in) const;
    double rateSurcharge(const EmeaCargoRouteInput& in) const;
    double rateLevyByRoute(const EmeaCargoRouteInput& in) const;
    double rateLoadingByClass(const EmeaCargoRouteInput& in) const;
    double rateReserveForTerm(const EmeaCargoRouteInput& in) const;
    double rateDiscountByClass(const EmeaCargoRouteInput& in) const;
    std::vector<std::string> validate(const EmeaCargoRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
