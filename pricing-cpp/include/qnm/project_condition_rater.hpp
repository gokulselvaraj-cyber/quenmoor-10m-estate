// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project condition inputs as supplied by the quoting front ends.
struct ProjectConditionInput {
    std::string condition_no{};
    std::string project_ref{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string peril_code{};
    int priority{};
    int line_count{};
};

/// ProjectConditionRater enriches project condition for the quarter-end accrual.
class ProjectConditionRater {
public:
    explicit ProjectConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectConditionInput& in) const;
    double rateDiscountForPeril(const ProjectConditionInput& in) const;
    double rateSurcharge(const ProjectConditionInput& in) const;
    double rateCommissionByRoute(const ProjectConditionInput& in) const;
    double rateSurchargeForTerm(const ProjectConditionInput& in) const;
    double rateLoadingByRoute(const ProjectConditionInput& in) const;
    double rateCommission(const ProjectConditionInput& in) const;
    double rateLevyForTerm(const ProjectConditionInput& in) const;
    std::vector<std::string> validate(const ProjectConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
