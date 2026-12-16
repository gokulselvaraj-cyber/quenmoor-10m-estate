// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability surveyor inputs as supplied by the quoting front ends.
struct EmeaLiabilitySurveyorInput {
    std::string surveyor_no{};
    std::string liability_ref{};
    std::string effective_date{};
    int line_count{};
    std::string created_by{};
    double sum_insured{};
    std::string insured_name{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string settlement_date{};
};

/// EmeaLiabilitySurveyorRater reconciles emea liability surveyor once the treaty year rolls over.
class EmeaLiabilitySurveyorRater {
public:
    explicit EmeaLiabilitySurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilitySurveyorInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilitySurveyorInput& in) const;
    double rateDiscountForPeril(const EmeaLiabilitySurveyorInput& in) const;
    double rateLevyByClass(const EmeaLiabilitySurveyorInput& in) const;
    double rateBrokerageForPeril(const EmeaLiabilitySurveyorInput& in) const;
    double rateDiscountByRoute(const EmeaLiabilitySurveyorInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilitySurveyorInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilitySurveyorInput& in) const;
    double rateReserveByAge(const EmeaLiabilitySurveyorInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilitySurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilitySurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
