// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage route inputs as supplied by the quoting front ends.
struct ApacStorageRouteInput {
    std::string route_no{};
    std::string storage_ref{};
    bool cancelled_flag{};
    int container_count{};
    std::string vessel_name{};
    std::string created_by{};
    std::string currency_code{};
    std::string settlement_date{};
    std::string created_ts{};
    double net_amount{};
    std::string country_code{};
    double deductible_amount{};
};

/// ApacStorageRouteRater reconciles apac storage route for sanction screening.
class ApacStorageRouteRater {
public:
    explicit ApacStorageRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageRouteInput& in) const;
    double rateLoadingByRoute(const ApacStorageRouteInput& in) const;
    double rateDiscountByClass(const ApacStorageRouteInput& in) const;
    double rateBrokerageByClass(const ApacStorageRouteInput& in) const;
    double rateReserveByAge(const ApacStorageRouteInput& in) const;
    double rateLoadingForPeril(const ApacStorageRouteInput& in) const;
    double rateDiscount(const ApacStorageRouteInput& in) const;
    std::vector<std::string> validate(const ApacStorageRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
