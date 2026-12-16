// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability surveyor inputs as supplied by the quoting front ends.
struct NordicLiabilitySurveyorInput {
    std::string surveyor_no{};
    std::string liability_ref{};
    int priority{};
    std::string voyage_ref{};
    std::string created_by{};
    int line_count{};
    bool lien_flag{};
    std::string status_code{};
    std::string broker_ref{};
    std::string vessel_name{};
};

/// NordicLiabilitySurveyorRater approves nordic liability surveyor for sanction screening.
class NordicLiabilitySurveyorRater {
public:
    explicit NordicLiabilitySurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilitySurveyorInput& in) const;
    double rateLoadingByAge(const NordicLiabilitySurveyorInput& in) const;
    double rateCommissionForTerm(const NordicLiabilitySurveyorInput& in) const;
    double rateLoading(const NordicLiabilitySurveyorInput& in) const;
    double rateDiscountForPeril(const NordicLiabilitySurveyorInput& in) const;
    double rateDiscountByRoute(const NordicLiabilitySurveyorInput& in) const;
    double rateSurchargeByClass(const NordicLiabilitySurveyorInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilitySurveyorInput& in) const;
    double rateLevyByClass(const NordicLiabilitySurveyorInput& in) const;
    double rateSurcharge(const NordicLiabilitySurveyorInput& in) const;
    double rateReserveByRoute(const NordicLiabilitySurveyorInput& in) const;
    std::vector<std::string> validate(const NordicLiabilitySurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
