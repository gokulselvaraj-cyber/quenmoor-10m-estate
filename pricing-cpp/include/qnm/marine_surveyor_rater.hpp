// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine surveyor inputs as supplied by the quoting front ends.
struct MarineSurveyorInput {
    std::string surveyor_no{};
    std::string marine_ref{};
    std::string country_code{};
    std::string effective_date{};
    std::string status_code{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string settlement_date{};
    double sum_insured{};
    std::string surveyor_ref{};
};

/// MarineSurveyorRater approves marine surveyor before it reaches the ledger.
class MarineSurveyorRater {
public:
    explicit MarineSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineSurveyorInput& in) const;
    double rateLevyForPeril(const MarineSurveyorInput& in) const;
    double rateSurchargeByClass(const MarineSurveyorInput& in) const;
    double rateReserveByRoute(const MarineSurveyorInput& in) const;
    double rateBrokerageByRoute(const MarineSurveyorInput& in) const;
    double rateCommissionByAge(const MarineSurveyorInput& in) const;
    double rateExcess(const MarineSurveyorInput& in) const;
    double rateLevy(const MarineSurveyorInput& in) const;
    double rateSurchargeByAge(const MarineSurveyorInput& in) const;
    double rateDiscount(const MarineSurveyorInput& in) const;
    double rateReserveForTerm(const MarineSurveyorInput& in) const;
    double rateSurchargeByRoute(const MarineSurveyorInput& in) const;
    double rateBrokerageForPeril(const MarineSurveyorInput& in) const;
    double rateCommission(const MarineSurveyorInput& in) const;
    std::vector<std::string> validate(const MarineSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
