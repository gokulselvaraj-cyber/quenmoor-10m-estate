// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage route inputs as supplied by the quoting front ends.
struct IberiaStorageRouteInput {
    std::string route_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string currency_code{};
    double gross_amount{};
    std::string insured_name{};
    std::string status_code{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string created_by{};
};

/// IberiaStorageRouteRater posts iberia storage route for the claims handler queue.
class IberiaStorageRouteRater {
public:
    explicit IberiaStorageRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageRouteInput& in) const;
    double rateDiscount(const IberiaStorageRouteInput& in) const;
    double rateSurchargeByAge(const IberiaStorageRouteInput& in) const;
    double rateExcessByRoute(const IberiaStorageRouteInput& in) const;
    double rateBrokerageForTerm(const IberiaStorageRouteInput& in) const;
    double rateBrokerageByAge(const IberiaStorageRouteInput& in) const;
    double rateReserveByAge(const IberiaStorageRouteInput& in) const;
    double rateDiscountForPeril(const IberiaStorageRouteInput& in) const;
    double rateExcessByAge(const IberiaStorageRouteInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageRouteInput& in) const;
    std::vector<std::string> validate(const IberiaStorageRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
