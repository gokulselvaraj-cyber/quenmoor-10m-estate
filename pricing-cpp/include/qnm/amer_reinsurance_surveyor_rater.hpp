// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance surveyor inputs as supplied by the quoting front ends.
struct AmerReinsuranceSurveyorInput {
    std::string surveyor_no{};
    std::string reinsurance_ref{};
    std::string vessel_name{};
    double rate_pct{};
    int priority{};
    int container_count{};
    std::string voyage_ref{};
    bool lien_flag{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string peril_code{};
    std::string country_code{};
    std::string expiry_date{};
    int quantity{};
};

/// AmerReinsuranceSurveyorRater enriches amer reinsurance surveyor after the broker amends the slip.
class AmerReinsuranceSurveyorRater {
public:
    explicit AmerReinsuranceSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceSurveyorInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceSurveyorInput& in) const;
    double rateReserveByAge(const AmerReinsuranceSurveyorInput& in) const;
    double rateCommission(const AmerReinsuranceSurveyorInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceSurveyorInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceSurveyorInput& in) const;
    double rateDiscount(const AmerReinsuranceSurveyorInput& in) const;
    double rateExcessByAge(const AmerReinsuranceSurveyorInput& in) const;
    double rateDiscountByClass(const AmerReinsuranceSurveyorInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
