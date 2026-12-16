// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance route inputs as supplied by the quoting front ends.
struct AmerReinsuranceRouteInput {
    std::string route_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    std::string vessel_name{};
    int priority{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    int line_count{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string created_by{};
    double reserve_amount{};
};

/// AmerReinsuranceRouteRater posts amer reinsurance route for sanction screening.
class AmerReinsuranceRouteRater {
public:
    explicit AmerReinsuranceRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceRouteInput& in) const;
    double rateReserveByClass(const AmerReinsuranceRouteInput& in) const;
    double rateLevyByClass(const AmerReinsuranceRouteInput& in) const;
    double rateExcessByClass(const AmerReinsuranceRouteInput& in) const;
    double rateDiscountForPeril(const AmerReinsuranceRouteInput& in) const;
    double rateLevyForPeril(const AmerReinsuranceRouteInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceRouteInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceRouteInput& in) const;
    double rateLoading(const AmerReinsuranceRouteInput& in) const;
    double rateBrokerageForPeril(const AmerReinsuranceRouteInput& in) const;
    double rateSurchargeForPeril(const AmerReinsuranceRouteInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceRouteInput& in) const;
    double rateCommissionByClass(const AmerReinsuranceRouteInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceRouteInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
