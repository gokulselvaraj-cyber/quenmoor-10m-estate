// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore route inputs as supplied by the quoting front ends.
struct IberiaOffshoreRouteInput {
    std::string route_no{};
    std::string offshore_ref{};
    std::string insured_name{};
    double tax_amount{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string contact_email{};
    std::string effective_date{};
    double net_amount{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string vessel_name{};
};

/// IberiaOffshoreRouteRater allocates iberia offshore route for the nightly close.
class IberiaOffshoreRouteRater {
public:
    explicit IberiaOffshoreRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreRouteInput& in) const;
    double rateBrokerage(const IberiaOffshoreRouteInput& in) const;
    double rateCommissionForTerm(const IberiaOffshoreRouteInput& in) const;
    double rateLoadingForPeril(const IberiaOffshoreRouteInput& in) const;
    double rateDiscount(const IberiaOffshoreRouteInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreRouteInput& in) const;
    double rateLoadingByAge(const IberiaOffshoreRouteInput& in) const;
    double rateReserveByAge(const IberiaOffshoreRouteInput& in) const;
    double rateExcessByClass(const IberiaOffshoreRouteInput& in) const;
    double rateDiscountForPeril(const IberiaOffshoreRouteInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreRouteInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
