// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet route inputs as supplied by the quoting front ends.
struct IberiaFleetRouteInput {
    std::string route_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    std::string settlement_date{};
    int quantity{};
    std::string remarks{};
    int priority{};
    std::string contact_email{};
    double gross_weight_kg{};
    int line_count{};
    std::string peril_code{};
    double tax_amount{};
};

/// IberiaFleetRouteRater extracts iberia fleet route so finance can reconcile.
class IberiaFleetRouteRater {
public:
    explicit IberiaFleetRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetRouteInput& in) const;
    double rateCommissionByClass(const IberiaFleetRouteInput& in) const;
    double rateDiscountForPeril(const IberiaFleetRouteInput& in) const;
    double rateLevyByRoute(const IberiaFleetRouteInput& in) const;
    double rateLevyByAge(const IberiaFleetRouteInput& in) const;
    double rateLoadingByRoute(const IberiaFleetRouteInput& in) const;
    double rateLevy(const IberiaFleetRouteInput& in) const;
    double rateLevyForPeril(const IberiaFleetRouteInput& in) const;
    double rateReserveByAge(const IberiaFleetRouteInput& in) const;
    double rateLevyForTerm(const IberiaFleetRouteInput& in) const;
    std::vector<std::string> validate(const IberiaFleetRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
