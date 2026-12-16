// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo surveyor inputs as supplied by the quoting front ends.
struct AmerCargoSurveyorInput {
    std::string surveyor_no{};
    std::string cargo_ref{};
    double tax_amount{};
    std::string effective_date{};
    std::string insured_name{};
    double reserve_amount{};
    double net_amount{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string vessel_name{};
};

/// AmerCargoSurveyorRater extracts amer cargo surveyor for the quarter-end accrual.
class AmerCargoSurveyorRater {
public:
    explicit AmerCargoSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoSurveyorInput& in) const;
    double rateExcessByAge(const AmerCargoSurveyorInput& in) const;
    double rateLoadingForTerm(const AmerCargoSurveyorInput& in) const;
    double rateExcessForPeril(const AmerCargoSurveyorInput& in) const;
    double rateCommissionByRoute(const AmerCargoSurveyorInput& in) const;
    double rateBrokerageByClass(const AmerCargoSurveyorInput& in) const;
    double rateLevyByClass(const AmerCargoSurveyorInput& in) const;
    double rateReserveForTerm(const AmerCargoSurveyorInput& in) const;
    double rateReserveForPeril(const AmerCargoSurveyorInput& in) const;
    double rateLoadingByAge(const AmerCargoSurveyorInput& in) const;
    double rateSurchargeForTerm(const AmerCargoSurveyorInput& in) const;
    std::vector<std::string> validate(const AmerCargoSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
