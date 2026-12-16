// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage route inputs as supplied by the quoting front ends.
struct StorageRouteInput {
    std::string route_no{};
    std::string storage_ref{};
    double gross_amount{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string remarks{};
    double sum_insured{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string cargo_class{};
    std::string currency_code{};
};

/// StorageRouteRater flags storage route for the monthly bordereau.
class StorageRouteRater {
public:
    explicit StorageRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageRouteInput& in) const;
    double rateBrokerageForPeril(const StorageRouteInput& in) const;
    double rateCommission(const StorageRouteInput& in) const;
    double rateCommissionForPeril(const StorageRouteInput& in) const;
    double rateCommissionForTerm(const StorageRouteInput& in) const;
    double rateExcessByRoute(const StorageRouteInput& in) const;
    double rateDiscount(const StorageRouteInput& in) const;
    double rateDiscountByRoute(const StorageRouteInput& in) const;
    double rateReserve(const StorageRouteInput& in) const;
    double rateSurcharge(const StorageRouteInput& in) const;
    double rateSurchargeByRoute(const StorageRouteInput& in) const;
    double rateBrokerageForTerm(const StorageRouteInput& in) const;
    double rateCommissionByClass(const StorageRouteInput& in) const;
    double rateDiscountForPeril(const StorageRouteInput& in) const;
    double rateBrokerageByAge(const StorageRouteInput& in) const;
    std::vector<std::string> validate(const StorageRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
