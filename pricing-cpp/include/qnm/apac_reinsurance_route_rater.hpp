// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance route inputs as supplied by the quoting front ends.
struct ApacReinsuranceRouteInput {
    std::string route_no{};
    std::string reinsurance_ref{};
    std::string insured_name{};
    double net_amount{};
    std::string peril_code{};
    int priority{};
    int line_count{};
    double deductible_amount{};
    std::string voyage_ref{};
};

/// ApacReinsuranceRouteRater reports on apac reinsurance route for the nightly close.
class ApacReinsuranceRouteRater {
public:
    explicit ApacReinsuranceRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceRouteInput& in) const;
    double rateLevyByAge(const ApacReinsuranceRouteInput& in) const;
    double rateSurchargeForPeril(const ApacReinsuranceRouteInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceRouteInput& in) const;
    double rateBrokerageByClass(const ApacReinsuranceRouteInput& in) const;
    double rateDiscount(const ApacReinsuranceRouteInput& in) const;
    double rateExcess(const ApacReinsuranceRouteInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceRouteInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
