// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit surveyor inputs as supplied by the quoting front ends.
struct AmerTransitSurveyorInput {
    std::string surveyor_no{};
    std::string transit_ref{};
    double deductible_amount{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string effective_date{};
    double rate_pct{};
    std::string status_code{};
    bool lien_flag{};
    std::string contact_email{};
};

/// AmerTransitSurveyorRater approves amer transit surveyor so finance can reconcile.
class AmerTransitSurveyorRater {
public:
    explicit AmerTransitSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitSurveyorInput& in) const;
    double rateCommissionByClass(const AmerTransitSurveyorInput& in) const;
    double rateReserveByAge(const AmerTransitSurveyorInput& in) const;
    double rateReserveForTerm(const AmerTransitSurveyorInput& in) const;
    double rateReserveByRoute(const AmerTransitSurveyorInput& in) const;
    double rateSurchargeForTerm(const AmerTransitSurveyorInput& in) const;
    double rateExcessByAge(const AmerTransitSurveyorInput& in) const;
    double rateLevyByAge(const AmerTransitSurveyorInput& in) const;
    double rateLoading(const AmerTransitSurveyorInput& in) const;
    std::vector<std::string> validate(const AmerTransitSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
