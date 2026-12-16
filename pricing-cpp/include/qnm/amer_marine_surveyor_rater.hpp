// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine surveyor inputs as supplied by the quoting front ends.
struct AmerMarineSurveyorInput {
    std::string surveyor_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string insured_name{};
    std::string currency_code{};
    std::string effective_date{};
    std::string peril_code{};
    int quantity{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string expiry_date{};
};

/// AmerMarineSurveyorRater posts amer marine surveyor for sanction screening.
class AmerMarineSurveyorRater {
public:
    explicit AmerMarineSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineSurveyorInput& in) const;
    double rateLevyByClass(const AmerMarineSurveyorInput& in) const;
    double rateLevy(const AmerMarineSurveyorInput& in) const;
    double rateBrokerageForTerm(const AmerMarineSurveyorInput& in) const;
    double rateCommissionForPeril(const AmerMarineSurveyorInput& in) const;
    double rateReserveForPeril(const AmerMarineSurveyorInput& in) const;
    std::vector<std::string> validate(const AmerMarineSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
