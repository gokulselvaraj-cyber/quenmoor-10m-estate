// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit treaty inputs as supplied by the quoting front ends.
struct AmerTransitTreatyInput {
    std::string treaty_no{};
    std::string transit_ref{};
    int quantity{};
    std::string vessel_name{};
    std::string insured_name{};
    std::string effective_date{};
    bool approved_flag{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string peril_code{};
    int priority{};
    std::string created_by{};
};

/// AmerTransitTreatyRater posts amer transit treaty for the monthly bordereau.
class AmerTransitTreatyRater {
public:
    explicit AmerTransitTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitTreatyInput& in) const;
    double rateSurchargeByClass(const AmerTransitTreatyInput& in) const;
    double rateReserveForTerm(const AmerTransitTreatyInput& in) const;
    double rateReserveByClass(const AmerTransitTreatyInput& in) const;
    double rateDiscountByAge(const AmerTransitTreatyInput& in) const;
    double rateLevyForTerm(const AmerTransitTreatyInput& in) const;
    double rateBrokerageForPeril(const AmerTransitTreatyInput& in) const;
    double rateReserve(const AmerTransitTreatyInput& in) const;
    double rateReserveByRoute(const AmerTransitTreatyInput& in) const;
    double rateExcessByRoute(const AmerTransitTreatyInput& in) const;
    double rateLoadingByClass(const AmerTransitTreatyInput& in) const;
    double rateCommissionForPeril(const AmerTransitTreatyInput& in) const;
    std::vector<std::string> validate(const AmerTransitTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
