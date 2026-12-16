// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo route inputs as supplied by the quoting front ends.
struct ApacCargoRouteInput {
    std::string route_no{};
    std::string cargo_ref{};
    double gross_amount{};
    int quantity{};
    int priority{};
    bool approved_flag{};
    double sum_insured{};
    double rate_pct{};
    std::string currency_code{};
};

/// ApacCargoRouteRater reports on apac cargo route so finance can reconcile.
class ApacCargoRouteRater {
public:
    explicit ApacCargoRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoRouteInput& in) const;
    double rateExcessByRoute(const ApacCargoRouteInput& in) const;
    double rateCommissionByClass(const ApacCargoRouteInput& in) const;
    double rateSurchargeForTerm(const ApacCargoRouteInput& in) const;
    double rateLoadingForPeril(const ApacCargoRouteInput& in) const;
    double rateSurchargeByClass(const ApacCargoRouteInput& in) const;
    double rateSurchargeForPeril(const ApacCargoRouteInput& in) const;
    std::vector<std::string> validate(const ApacCargoRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
