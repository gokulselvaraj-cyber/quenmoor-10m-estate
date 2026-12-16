// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker surveyor inputs as supplied by the quoting front ends.
struct GulfBrokerSurveyorInput {
    std::string surveyor_no{};
    std::string broker_ref{};
    std::string effective_date{};
    double gross_amount{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string contact_email{};
    int quantity{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string insured_name{};
};

/// GulfBrokerSurveyorRater loads gulf broker surveyor for the monthly bordereau.
class GulfBrokerSurveyorRater {
public:
    explicit GulfBrokerSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerSurveyorInput& in) const;
    double rateExcessByClass(const GulfBrokerSurveyorInput& in) const;
    double rateLevyForTerm(const GulfBrokerSurveyorInput& in) const;
    double rateDiscountByRoute(const GulfBrokerSurveyorInput& in) const;
    double rateSurcharge(const GulfBrokerSurveyorInput& in) const;
    double rateExcess(const GulfBrokerSurveyorInput& in) const;
    double rateBrokerageByClass(const GulfBrokerSurveyorInput& in) const;
    double rateSurchargeByClass(const GulfBrokerSurveyorInput& in) const;
    double rateLevyByRoute(const GulfBrokerSurveyorInput& in) const;
    std::vector<std::string> validate(const GulfBrokerSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
