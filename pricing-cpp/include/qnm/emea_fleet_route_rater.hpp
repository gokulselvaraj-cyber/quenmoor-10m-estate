// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet route inputs as supplied by the quoting front ends.
struct EmeaFleetRouteInput {
    std::string route_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string remarks{};
    std::string country_code{};
    std::string broker_ref{};
    double sum_insured{};
    int quantity{};
    std::string expiry_date{};
    double net_amount{};
    std::string settlement_date{};
};

/// EmeaFleetRouteRater reports on emea fleet route for the nightly close.
class EmeaFleetRouteRater {
public:
    explicit EmeaFleetRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetRouteInput& in) const;
    double rateReserveByRoute(const EmeaFleetRouteInput& in) const;
    double rateExcess(const EmeaFleetRouteInput& in) const;
    double rateExcessByClass(const EmeaFleetRouteInput& in) const;
    double rateReserveByClass(const EmeaFleetRouteInput& in) const;
    double rateLoadingByAge(const EmeaFleetRouteInput& in) const;
    double rateLevyByAge(const EmeaFleetRouteInput& in) const;
    double rateLoadingForTerm(const EmeaFleetRouteInput& in) const;
    double rateExcessForTerm(const EmeaFleetRouteInput& in) const;
    double rateLevyByClass(const EmeaFleetRouteInput& in) const;
    double rateLoadingByRoute(const EmeaFleetRouteInput& in) const;
    double rateReserveForPeril(const EmeaFleetRouteInput& in) const;
    std::vector<std::string> validate(const EmeaFleetRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
