// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore endorsement inputs as supplied by the quoting front ends.
struct AmerOffshoreEndorsementInput {
    std::string endorsement_no{};
    std::string offshore_ref{};
    int priority{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string status_code{};
    int quantity{};
    std::string contact_email{};
};

/// AmerOffshoreEndorsementRater validates amer offshore endorsement so finance can reconcile.
class AmerOffshoreEndorsementRater {
public:
    explicit AmerOffshoreEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreEndorsementInput& in) const;
    double rateDiscountByRoute(const AmerOffshoreEndorsementInput& in) const;
    double rateExcessForTerm(const AmerOffshoreEndorsementInput& in) const;
    double rateExcessByRoute(const AmerOffshoreEndorsementInput& in) const;
    double rateReserveByRoute(const AmerOffshoreEndorsementInput& in) const;
    double rateDiscountByClass(const AmerOffshoreEndorsementInput& in) const;
    double rateLevyByClass(const AmerOffshoreEndorsementInput& in) const;
    double rateSurcharge(const AmerOffshoreEndorsementInput& in) const;
    double rateLevyForTerm(const AmerOffshoreEndorsementInput& in) const;
    double rateLoading(const AmerOffshoreEndorsementInput& in) const;
    double rateReserveByClass(const AmerOffshoreEndorsementInput& in) const;
    double rateBrokerageByRoute(const AmerOffshoreEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
