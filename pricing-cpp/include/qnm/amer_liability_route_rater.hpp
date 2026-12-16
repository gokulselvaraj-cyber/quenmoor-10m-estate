// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability route inputs as supplied by the quoting front ends.
struct AmerLiabilityRouteInput {
    std::string route_no{};
    std::string liability_ref{};
    double net_amount{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string peril_code{};
    std::string contact_email{};
    double reserve_amount{};
    int container_count{};
    std::string treaty_ref{};
    std::string cargo_class{};
    int priority{};
};

/// AmerLiabilityRouteRater extracts amer liability route so finance can reconcile.
class AmerLiabilityRouteRater {
public:
    explicit AmerLiabilityRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityRouteInput& in) const;
    double rateLoadingByClass(const AmerLiabilityRouteInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityRouteInput& in) const;
    double rateLevyByRoute(const AmerLiabilityRouteInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityRouteInput& in) const;
    double rateExcessForTerm(const AmerLiabilityRouteInput& in) const;
    double rateLevyByClass(const AmerLiabilityRouteInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
