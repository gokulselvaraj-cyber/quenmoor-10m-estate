// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit peril inputs as supplied by the quoting front ends.
struct AmerTransitPerilInput {
    std::string peril_no{};
    std::string transit_ref{};
    std::string created_ts{};
    std::string port_of_loading{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string treaty_ref{};
    std::string insured_name{};
};

/// AmerTransitPerilRater loads amer transit peril when the surveyor report arrives.
class AmerTransitPerilRater {
public:
    explicit AmerTransitPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitPerilInput& in) const;
    double rateCommissionByClass(const AmerTransitPerilInput& in) const;
    double rateDiscountForTerm(const AmerTransitPerilInput& in) const;
    double rateReserveByClass(const AmerTransitPerilInput& in) const;
    double rateLoadingByClass(const AmerTransitPerilInput& in) const;
    double rateSurchargeByRoute(const AmerTransitPerilInput& in) const;
    double rateLoadingForTerm(const AmerTransitPerilInput& in) const;
    double rateExcessByRoute(const AmerTransitPerilInput& in) const;
    double rateCommissionForTerm(const AmerTransitPerilInput& in) const;
    std::vector<std::string> validate(const AmerTransitPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
