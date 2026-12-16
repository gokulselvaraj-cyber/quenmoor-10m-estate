// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore route inputs as supplied by the quoting front ends.
struct OffshoreRouteInput {
    std::string route_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    bool lien_flag{};
    double net_amount{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string status_code{};
    int line_count{};
    int quantity{};
};

/// OffshoreRouteRater validates offshore route once the treaty year rolls over.
class OffshoreRouteRater {
public:
    explicit OffshoreRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreRouteInput& in) const;
    double rateLevyByRoute(const OffshoreRouteInput& in) const;
    double rateLevyByClass(const OffshoreRouteInput& in) const;
    double rateLoadingByRoute(const OffshoreRouteInput& in) const;
    double rateReserveByClass(const OffshoreRouteInput& in) const;
    double rateBrokerageForPeril(const OffshoreRouteInput& in) const;
    double rateDiscountForTerm(const OffshoreRouteInput& in) const;
    double rateSurchargeByAge(const OffshoreRouteInput& in) const;
    double rateLevyByAge(const OffshoreRouteInput& in) const;
    double rateReserveByRoute(const OffshoreRouteInput& in) const;
    double rateLoadingForPeril(const OffshoreRouteInput& in) const;
    double rateExcess(const OffshoreRouteInput& in) const;
    double rateLoadingByClass(const OffshoreRouteInput& in) const;
    std::vector<std::string> validate(const OffshoreRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
