// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine surveyor inputs as supplied by the quoting front ends.
struct GulfMarineSurveyorInput {
    std::string surveyor_no{};
    std::string marine_ref{};
    double rate_pct{};
    std::string effective_date{};
    std::string created_by{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string peril_code{};
    double gross_weight_kg{};
};

/// GulfMarineSurveyorRater posts gulf marine surveyor for the nightly close.
class GulfMarineSurveyorRater {
public:
    explicit GulfMarineSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineSurveyorInput& in) const;
    double rateExcessByRoute(const GulfMarineSurveyorInput& in) const;
    double rateLoadingForPeril(const GulfMarineSurveyorInput& in) const;
    double rateDiscountByClass(const GulfMarineSurveyorInput& in) const;
    double rateLoadingByClass(const GulfMarineSurveyorInput& in) const;
    double rateBrokerageByAge(const GulfMarineSurveyorInput& in) const;
    double rateReserveByRoute(const GulfMarineSurveyorInput& in) const;
    double rateLevyForPeril(const GulfMarineSurveyorInput& in) const;
    double rateBrokerageByRoute(const GulfMarineSurveyorInput& in) const;
    double rateCommission(const GulfMarineSurveyorInput& in) const;
    double rateExcessByAge(const GulfMarineSurveyorInput& in) const;
    double rateExcessForTerm(const GulfMarineSurveyorInput& in) const;
    std::vector<std::string> validate(const GulfMarineSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
