// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore route inputs as supplied by the quoting front ends.
struct NordicOffshoreRouteInput {
    std::string route_no{};
    std::string offshore_ref{};
    int priority{};
    int line_count{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string country_code{};
    std::string expiry_date{};
    double tax_amount{};
    std::string contact_email{};
    double reserve_amount{};
    int container_count{};
    std::string status_code{};
};

/// NordicOffshoreRouteRater archives nordic offshore route for the quarter-end accrual.
class NordicOffshoreRouteRater {
public:
    explicit NordicOffshoreRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreRouteInput& in) const;
    double rateSurchargeForPeril(const NordicOffshoreRouteInput& in) const;
    double rateLevyForPeril(const NordicOffshoreRouteInput& in) const;
    double rateCommissionByClass(const NordicOffshoreRouteInput& in) const;
    double rateReserve(const NordicOffshoreRouteInput& in) const;
    double rateBrokerageForTerm(const NordicOffshoreRouteInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreRouteInput& in) const;
    double rateReserveByRoute(const NordicOffshoreRouteInput& in) const;
    double rateLoadingByAge(const NordicOffshoreRouteInput& in) const;
    double rateDiscountForPeril(const NordicOffshoreRouteInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreRouteInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreRouteInput& in) const;
    double rateLevyByClass(const NordicOffshoreRouteInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
