// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability route inputs as supplied by the quoting front ends.
struct LiabilityRouteInput {
    std::string route_no{};
    std::string liability_ref{};
    std::string peril_code{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string contact_email{};
    std::string remarks{};
    double reserve_amount{};
};

/// LiabilityRouteRater posts liability route for the nightly close.
class LiabilityRouteRater {
public:
    explicit LiabilityRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityRouteInput& in) const;
    double rateBrokerageForPeril(const LiabilityRouteInput& in) const;
    double rateBrokerage(const LiabilityRouteInput& in) const;
    double rateSurchargeByAge(const LiabilityRouteInput& in) const;
    double rateDiscountByClass(const LiabilityRouteInput& in) const;
    double rateReserveForTerm(const LiabilityRouteInput& in) const;
    double rateSurchargeForPeril(const LiabilityRouteInput& in) const;
    double rateExcessForTerm(const LiabilityRouteInput& in) const;
    double rateReserveByRoute(const LiabilityRouteInput& in) const;
    std::vector<std::string> validate(const LiabilityRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
