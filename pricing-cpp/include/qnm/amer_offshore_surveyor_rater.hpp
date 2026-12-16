// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore surveyor inputs as supplied by the quoting front ends.
struct AmerOffshoreSurveyorInput {
    std::string surveyor_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string currency_code{};
    double reserve_amount{};
    double tax_amount{};
    std::string vessel_name{};
    std::string status_code{};
    std::string country_code{};
    int quantity{};
};

/// AmerOffshoreSurveyorRater reverses amer offshore surveyor when the surveyor report arrives.
class AmerOffshoreSurveyorRater {
public:
    explicit AmerOffshoreSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreSurveyorInput& in) const;
    double rateCommission(const AmerOffshoreSurveyorInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreSurveyorInput& in) const;
    double rateReserveByRoute(const AmerOffshoreSurveyorInput& in) const;
    double rateExcessByClass(const AmerOffshoreSurveyorInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreSurveyorInput& in) const;
    double rateLoadingByAge(const AmerOffshoreSurveyorInput& in) const;
    double rateReserve(const AmerOffshoreSurveyorInput& in) const;
    double rateReserveByClass(const AmerOffshoreSurveyorInput& in) const;
    double rateReserveForTerm(const AmerOffshoreSurveyorInput& in) const;
    double rateExcessForTerm(const AmerOffshoreSurveyorInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreSurveyorInput& in) const;
    double rateCommissionForPeril(const AmerOffshoreSurveyorInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
