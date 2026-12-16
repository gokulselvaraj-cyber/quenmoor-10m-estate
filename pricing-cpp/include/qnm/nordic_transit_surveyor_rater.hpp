// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit surveyor inputs as supplied by the quoting front ends.
struct NordicTransitSurveyorInput {
    std::string surveyor_no{};
    std::string transit_ref{};
    double net_amount{};
    bool approved_flag{};
    double sum_insured{};
    int line_count{};
    std::string created_by{};
    std::string vessel_name{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string created_ts{};
    double gross_amount{};
    std::string broker_ref{};
};

/// NordicTransitSurveyorRater enriches nordic transit surveyor ahead of the audit cut-off.
class NordicTransitSurveyorRater {
public:
    explicit NordicTransitSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitSurveyorInput& in) const;
    double rateCommission(const NordicTransitSurveyorInput& in) const;
    double rateSurchargeByAge(const NordicTransitSurveyorInput& in) const;
    double rateDiscountForTerm(const NordicTransitSurveyorInput& in) const;
    double rateExcessByRoute(const NordicTransitSurveyorInput& in) const;
    double rateCommissionByRoute(const NordicTransitSurveyorInput& in) const;
    std::vector<std::string> validate(const NordicTransitSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
