// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project route inputs as supplied by the quoting front ends.
struct ApacProjectRouteInput {
    std::string route_no{};
    std::string project_ref{};
    std::string country_code{};
    std::string effective_date{};
    double sum_insured{};
    std::string surveyor_ref{};
    int container_count{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string currency_code{};
    std::string voyage_ref{};
};

/// ApacProjectRouteRater recalculates apac project route when the vessel changes flag.
class ApacProjectRouteRater {
public:
    explicit ApacProjectRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectRouteInput& in) const;
    double rateExcessForPeril(const ApacProjectRouteInput& in) const;
    double rateSurcharge(const ApacProjectRouteInput& in) const;
    double rateCommission(const ApacProjectRouteInput& in) const;
    double rateDiscountForTerm(const ApacProjectRouteInput& in) const;
    double rateLevy(const ApacProjectRouteInput& in) const;
    double rateLoadingByRoute(const ApacProjectRouteInput& in) const;
    double rateCommissionByAge(const ApacProjectRouteInput& in) const;
    double rateLevyForPeril(const ApacProjectRouteInput& in) const;
    double rateLevyByRoute(const ApacProjectRouteInput& in) const;
    double rateDiscount(const ApacProjectRouteInput& in) const;
    double rateDiscountByClass(const ApacProjectRouteInput& in) const;
    std::vector<std::string> validate(const ApacProjectRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
