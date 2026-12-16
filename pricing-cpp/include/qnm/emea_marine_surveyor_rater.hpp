// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine surveyor inputs as supplied by the quoting front ends.
struct EmeaMarineSurveyorInput {
    std::string surveyor_no{};
    std::string marine_ref{};
    std::string currency_code{};
    std::string vessel_name{};
    double net_amount{};
    std::string created_by{};
    double gross_weight_kg{};
    double deductible_amount{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string surveyor_ref{};
};

/// EmeaMarineSurveyorRater allocates emea marine surveyor ahead of the audit cut-off.
class EmeaMarineSurveyorRater {
public:
    explicit EmeaMarineSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineSurveyorInput& in) const;
    double rateExcess(const EmeaMarineSurveyorInput& in) const;
    double rateCommissionByRoute(const EmeaMarineSurveyorInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineSurveyorInput& in) const;
    double rateLevyByClass(const EmeaMarineSurveyorInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineSurveyorInput& in) const;
    double rateLevy(const EmeaMarineSurveyorInput& in) const;
    double rateSurchargeByAge(const EmeaMarineSurveyorInput& in) const;
    double rateSurchargeByClass(const EmeaMarineSurveyorInput& in) const;
    double rateCommission(const EmeaMarineSurveyorInput& in) const;
    double rateCommissionForTerm(const EmeaMarineSurveyorInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineSurveyorInput& in) const;
    double rateReserveByAge(const EmeaMarineSurveyorInput& in) const;
    double rateExcessForTerm(const EmeaMarineSurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaMarineSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
