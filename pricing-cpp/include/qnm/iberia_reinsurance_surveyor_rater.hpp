// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance surveyor inputs as supplied by the quoting front ends.
struct IberiaReinsuranceSurveyorInput {
    std::string surveyor_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string broker_ref{};
    bool cancelled_flag{};
    int line_count{};
    std::string country_code{};
    std::string settlement_date{};
    double sum_insured{};
    std::string port_of_loading{};
};

/// IberiaReinsuranceSurveyorRater archives iberia reinsurance surveyor for the monthly bordereau.
class IberiaReinsuranceSurveyorRater {
public:
    explicit IberiaReinsuranceSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceSurveyorInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceSurveyorInput& in) const;
    double rateReserveByClass(const IberiaReinsuranceSurveyorInput& in) const;
    double rateReserveForTerm(const IberiaReinsuranceSurveyorInput& in) const;
    double rateLevyByRoute(const IberiaReinsuranceSurveyorInput& in) const;
    double rateBrokerage(const IberiaReinsuranceSurveyorInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsuranceSurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
