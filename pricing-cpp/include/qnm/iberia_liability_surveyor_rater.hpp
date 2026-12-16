// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability surveyor inputs as supplied by the quoting front ends.
struct IberiaLiabilitySurveyorInput {
    std::string surveyor_no{};
    std::string liability_ref{};
    std::string created_ts{};
    std::string cargo_class{};
    std::string status_code{};
    double gross_amount{};
    double reserve_amount{};
    double sum_insured{};
    std::string country_code{};
    std::string insured_name{};
    int priority{};
    std::string currency_code{};
    std::string treaty_ref{};
};

/// IberiaLiabilitySurveyorRater reverses iberia liability surveyor for sanction screening.
class IberiaLiabilitySurveyorRater {
public:
    explicit IberiaLiabilitySurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilitySurveyorInput& in) const;
    double rateDiscount(const IberiaLiabilitySurveyorInput& in) const;
    double rateLoadingForPeril(const IberiaLiabilitySurveyorInput& in) const;
    double rateLevy(const IberiaLiabilitySurveyorInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilitySurveyorInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilitySurveyorInput& in) const;
    double rateSurcharge(const IberiaLiabilitySurveyorInput& in) const;
    double rateLevyByRoute(const IberiaLiabilitySurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilitySurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
