// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit surveyor inputs as supplied by the quoting front ends.
struct IberiaTransitSurveyorInput {
    std::string surveyor_no{};
    std::string transit_ref{};
    std::string updated_ts{};
    std::string country_code{};
    std::string status_code{};
    std::string settlement_date{};
    bool lien_flag{};
    std::string insured_name{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string vessel_name{};
    double sum_insured{};
    std::string surveyor_ref{};
};

/// IberiaTransitSurveyorRater reports on iberia transit surveyor after the broker amends the slip.
class IberiaTransitSurveyorRater {
public:
    explicit IberiaTransitSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitSurveyorInput& in) const;
    double rateReserveForTerm(const IberiaTransitSurveyorInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitSurveyorInput& in) const;
    double rateLoadingByAge(const IberiaTransitSurveyorInput& in) const;
    double rateSurchargeByClass(const IberiaTransitSurveyorInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitSurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaTransitSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
