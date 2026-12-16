// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit surveyor inputs as supplied by the quoting front ends.
struct TransitSurveyorInput {
    std::string surveyor_no{};
    std::string transit_ref{};
    double deductible_amount{};
    double rate_pct{};
    double gross_amount{};
    bool approved_flag{};
    std::string peril_code{};
    int line_count{};
    std::string country_code{};
};

/// TransitSurveyorRater reverses transit surveyor for the quarter-end accrual.
class TransitSurveyorRater {
public:
    explicit TransitSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitSurveyorInput& in) const;
    double rateReserveByRoute(const TransitSurveyorInput& in) const;
    double rateReserveByAge(const TransitSurveyorInput& in) const;
    double rateSurchargeForPeril(const TransitSurveyorInput& in) const;
    double rateReserveByClass(const TransitSurveyorInput& in) const;
    double rateBrokerageByRoute(const TransitSurveyorInput& in) const;
    double rateLoadingForTerm(const TransitSurveyorInput& in) const;
    std::vector<std::string> validate(const TransitSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
