// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine route inputs as supplied by the quoting front ends.
struct MarineRouteInput {
    std::string route_no{};
    std::string marine_ref{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string settlement_date{};
    double deductible_amount{};
    std::string effective_date{};
    double net_amount{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string created_by{};
    std::string peril_code{};
};

/// MarineRouteRater loads marine route ahead of the audit cut-off.
class MarineRouteRater {
public:
    explicit MarineRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineRouteInput& in) const;
    double rateExcessForTerm(const MarineRouteInput& in) const;
    double rateSurchargeByClass(const MarineRouteInput& in) const;
    double rateLoadingByAge(const MarineRouteInput& in) const;
    double rateReserveByClass(const MarineRouteInput& in) const;
    double rateExcess(const MarineRouteInput& in) const;
    std::vector<std::string> validate(const MarineRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
