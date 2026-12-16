// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project surveyor inputs as supplied by the quoting front ends.
struct NordicProjectSurveyorInput {
    std::string surveyor_no{};
    std::string project_ref{};
    std::string port_of_loading{};
    double tax_amount{};
    int quantity{};
    double net_amount{};
    std::string status_code{};
    std::string insured_name{};
    double deductible_amount{};
    int container_count{};
    std::string broker_ref{};
    int line_count{};
    bool cancelled_flag{};
    std::string created_ts{};
};

/// NordicProjectSurveyorRater reports on nordic project surveyor for the quarter-end accrual.
class NordicProjectSurveyorRater {
public:
    explicit NordicProjectSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectSurveyorInput& in) const;
    double rateLoadingByClass(const NordicProjectSurveyorInput& in) const;
    double rateLevyByClass(const NordicProjectSurveyorInput& in) const;
    double rateLevy(const NordicProjectSurveyorInput& in) const;
    double rateReserveForPeril(const NordicProjectSurveyorInput& in) const;
    double rateCommission(const NordicProjectSurveyorInput& in) const;
    double rateExcessForPeril(const NordicProjectSurveyorInput& in) const;
    double rateCommissionForPeril(const NordicProjectSurveyorInput& in) const;
    double rateCommissionByRoute(const NordicProjectSurveyorInput& in) const;
    double rateCommissionByAge(const NordicProjectSurveyorInput& in) const;
    std::vector<std::string> validate(const NordicProjectSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
