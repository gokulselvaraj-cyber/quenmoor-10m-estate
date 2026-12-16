// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet surveyor inputs as supplied by the quoting front ends.
struct AmerFleetSurveyorInput {
    std::string surveyor_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string cargo_class{};
    double sum_insured{};
    std::string country_code{};
    std::string remarks{};
    int line_count{};
    std::string updated_ts{};
    double deductible_amount{};
    double reserve_amount{};
    int priority{};
    std::string status_code{};
    double gross_amount{};
};

/// AmerFleetSurveyorRater extracts amer fleet surveyor for the quarter-end accrual.
class AmerFleetSurveyorRater {
public:
    explicit AmerFleetSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetSurveyorInput& in) const;
    double rateLevyForTerm(const AmerFleetSurveyorInput& in) const;
    double rateReserveByRoute(const AmerFleetSurveyorInput& in) const;
    double rateLevyByAge(const AmerFleetSurveyorInput& in) const;
    double rateExcessByAge(const AmerFleetSurveyorInput& in) const;
    std::vector<std::string> validate(const AmerFleetSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
