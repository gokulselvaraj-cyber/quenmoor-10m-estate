// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore surveyor inputs as supplied by the quoting front ends.
struct IberiaOffshoreSurveyorInput {
    std::string surveyor_no{};
    std::string offshore_ref{};
    double tax_amount{};
    double gross_amount{};
    std::string updated_ts{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string peril_code{};
    bool approved_flag{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string effective_date{};
    std::string port_of_loading{};
    int priority{};
};

/// IberiaOffshoreSurveyorRater allocates iberia offshore surveyor for the claims handler queue.
class IberiaOffshoreSurveyorRater {
public:
    explicit IberiaOffshoreSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreSurveyorInput& in) const;
    double rateReserveByClass(const IberiaOffshoreSurveyorInput& in) const;
    double rateReserveForPeril(const IberiaOffshoreSurveyorInput& in) const;
    double rateBrokerageByAge(const IberiaOffshoreSurveyorInput& in) const;
    double rateCommission(const IberiaOffshoreSurveyorInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreSurveyorInput& in) const;
    double rateExcessByRoute(const IberiaOffshoreSurveyorInput& in) const;
    double rateDiscount(const IberiaOffshoreSurveyorInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreSurveyorInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreSurveyorInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshoreSurveyorInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreSurveyorInput& in) const;
    double rateLevy(const IberiaOffshoreSurveyorInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreSurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
