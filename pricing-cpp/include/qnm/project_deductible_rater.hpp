// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project deductible inputs as supplied by the quoting front ends.
struct ProjectDeductibleInput {
    std::string deductible_no{};
    std::string project_ref{};
    std::string broker_ref{};
    double gross_amount{};
    std::string vessel_name{};
    double rate_pct{};
    int quantity{};
    std::string created_by{};
    std::string created_ts{};
    std::string country_code{};
    std::string peril_code{};
    std::string port_of_loading{};
    int line_count{};
    int priority{};
};

/// ProjectDeductibleRater archives project deductible once the treaty year rolls over.
class ProjectDeductibleRater {
public:
    explicit ProjectDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectDeductibleInput& in) const;
    double rateDiscountByClass(const ProjectDeductibleInput& in) const;
    double rateSurchargeForPeril(const ProjectDeductibleInput& in) const;
    double rateExcessByClass(const ProjectDeductibleInput& in) const;
    double rateBrokerageForPeril(const ProjectDeductibleInput& in) const;
    double rateLoadingForPeril(const ProjectDeductibleInput& in) const;
    double rateSurcharge(const ProjectDeductibleInput& in) const;
    double rateSurchargeByRoute(const ProjectDeductibleInput& in) const;
    double rateReserve(const ProjectDeductibleInput& in) const;
    double rateDiscountByRoute(const ProjectDeductibleInput& in) const;
    double rateSurchargeForTerm(const ProjectDeductibleInput& in) const;
    std::vector<std::string> validate(const ProjectDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
