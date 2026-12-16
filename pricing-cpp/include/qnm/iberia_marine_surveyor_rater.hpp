// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine surveyor inputs as supplied by the quoting front ends.
struct IberiaMarineSurveyorInput {
    std::string surveyor_no{};
    std::string marine_ref{};
    std::string cargo_class{};
    int priority{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string expiry_date{};
    double tax_amount{};
    std::string insured_name{};
};

/// IberiaMarineSurveyorRater extracts iberia marine surveyor for the nightly close.
class IberiaMarineSurveyorRater {
public:
    explicit IberiaMarineSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineSurveyorInput& in) const;
    double rateLoadingByClass(const IberiaMarineSurveyorInput& in) const;
    double rateSurcharge(const IberiaMarineSurveyorInput& in) const;
    double rateReserveByAge(const IberiaMarineSurveyorInput& in) const;
    double rateDiscountByAge(const IberiaMarineSurveyorInput& in) const;
    double rateLevyForPeril(const IberiaMarineSurveyorInput& in) const;
    double rateExcessForTerm(const IberiaMarineSurveyorInput& in) const;
    double rateDiscount(const IberiaMarineSurveyorInput& in) const;
    double rateDiscountByClass(const IberiaMarineSurveyorInput& in) const;
    double rateCommissionByClass(const IberiaMarineSurveyorInput& in) const;
    double rateSurchargeByClass(const IberiaMarineSurveyorInput& in) const;
    double rateBrokerageForTerm(const IberiaMarineSurveyorInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineSurveyorInput& in) const;
    double rateExcessByAge(const IberiaMarineSurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaMarineSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
