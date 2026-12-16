// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage route inputs as supplied by the quoting front ends.
struct GulfStorageRouteInput {
    std::string route_no{};
    std::string storage_ref{};
    double gross_weight_kg{};
    double sum_insured{};
    int line_count{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string updated_ts{};
    int priority{};
};

/// GulfStorageRouteRater recalculates gulf storage route once the treaty year rolls over.
class GulfStorageRouteRater {
public:
    explicit GulfStorageRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageRouteInput& in) const;
    double rateSurchargeByRoute(const GulfStorageRouteInput& in) const;
    double rateLoadingForPeril(const GulfStorageRouteInput& in) const;
    double rateLoadingByRoute(const GulfStorageRouteInput& in) const;
    double rateBrokerageForTerm(const GulfStorageRouteInput& in) const;
    double rateBrokerage(const GulfStorageRouteInput& in) const;
    double rateExcessForTerm(const GulfStorageRouteInput& in) const;
    double rateReserveByClass(const GulfStorageRouteInput& in) const;
    double rateReserveForTerm(const GulfStorageRouteInput& in) const;
    double rateDiscountByAge(const GulfStorageRouteInput& in) const;
    std::vector<std::string> validate(const GulfStorageRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
