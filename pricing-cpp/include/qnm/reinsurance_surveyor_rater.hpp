// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance surveyor inputs as supplied by the quoting front ends.
struct ReinsuranceSurveyorInput {
    std::string surveyor_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    int priority{};
    double deductible_amount{};
    double net_amount{};
    std::string status_code{};
    std::string insured_name{};
    double gross_amount{};
};

/// ReinsuranceSurveyorRater re-rates reinsurance surveyor for sanction screening.
class ReinsuranceSurveyorRater {
public:
    explicit ReinsuranceSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceSurveyorInput& in) const;
    double rateReserve(const ReinsuranceSurveyorInput& in) const;
    double rateExcessByRoute(const ReinsuranceSurveyorInput& in) const;
    double rateDiscountByAge(const ReinsuranceSurveyorInput& in) const;
    double rateReserveByAge(const ReinsuranceSurveyorInput& in) const;
    double rateDiscount(const ReinsuranceSurveyorInput& in) const;
    double rateCommissionByClass(const ReinsuranceSurveyorInput& in) const;
    double rateBrokerageByRoute(const ReinsuranceSurveyorInput& in) const;
    double rateLoadingForPeril(const ReinsuranceSurveyorInput& in) const;
    double rateLevyForTerm(const ReinsuranceSurveyorInput& in) const;
    double rateBrokerage(const ReinsuranceSurveyorInput& in) const;
    double rateLevyByRoute(const ReinsuranceSurveyorInput& in) const;
    double rateExcessByAge(const ReinsuranceSurveyorInput& in) const;
    std::vector<std::string> validate(const ReinsuranceSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
