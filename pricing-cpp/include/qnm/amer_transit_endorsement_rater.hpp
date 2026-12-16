// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit endorsement inputs as supplied by the quoting front ends.
struct AmerTransitEndorsementInput {
    std::string endorsement_no{};
    std::string transit_ref{};
    bool approved_flag{};
    std::string currency_code{};
    int line_count{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string insured_name{};
};

/// AmerTransitEndorsementRater enriches amer transit endorsement once the treaty year rolls over.
class AmerTransitEndorsementRater {
public:
    explicit AmerTransitEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitEndorsementInput& in) const;
    double rateBrokerage(const AmerTransitEndorsementInput& in) const;
    double rateCommissionForPeril(const AmerTransitEndorsementInput& in) const;
    double rateCommissionByAge(const AmerTransitEndorsementInput& in) const;
    double rateReserveByAge(const AmerTransitEndorsementInput& in) const;
    double rateReserve(const AmerTransitEndorsementInput& in) const;
    double rateDiscountForTerm(const AmerTransitEndorsementInput& in) const;
    double rateSurchargeForPeril(const AmerTransitEndorsementInput& in) const;
    double rateSurcharge(const AmerTransitEndorsementInput& in) const;
    double rateDiscountForPeril(const AmerTransitEndorsementInput& in) const;
    double rateExcessByRoute(const AmerTransitEndorsementInput& in) const;
    double rateLoadingByRoute(const AmerTransitEndorsementInput& in) const;
    double rateCommissionForTerm(const AmerTransitEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerTransitEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
