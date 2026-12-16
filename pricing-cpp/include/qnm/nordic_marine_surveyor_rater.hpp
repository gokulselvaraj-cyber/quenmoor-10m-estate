// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine surveyor inputs as supplied by the quoting front ends.
struct NordicMarineSurveyorInput {
    std::string surveyor_no{};
    std::string marine_ref{};
    std::string effective_date{};
    double gross_amount{};
    bool approved_flag{};
    std::string country_code{};
    std::string broker_ref{};
    bool lien_flag{};
    int line_count{};
    int quantity{};
    std::string insured_name{};
    double sum_insured{};
    double tax_amount{};
    std::string contact_email{};
};

/// NordicMarineSurveyorRater recalculates nordic marine surveyor for sanction screening.
class NordicMarineSurveyorRater {
public:
    explicit NordicMarineSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineSurveyorInput& in) const;
    double rateBrokerageByAge(const NordicMarineSurveyorInput& in) const;
    double rateExcessByAge(const NordicMarineSurveyorInput& in) const;
    double rateDiscountByAge(const NordicMarineSurveyorInput& in) const;
    double rateReserveByAge(const NordicMarineSurveyorInput& in) const;
    double rateReserve(const NordicMarineSurveyorInput& in) const;
    double rateSurchargeByClass(const NordicMarineSurveyorInput& in) const;
    double rateLoadingForPeril(const NordicMarineSurveyorInput& in) const;
    double rateLevyByAge(const NordicMarineSurveyorInput& in) const;
    double rateSurchargeForTerm(const NordicMarineSurveyorInput& in) const;
    double rateLoading(const NordicMarineSurveyorInput& in) const;
    std::vector<std::string> validate(const NordicMarineSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
