// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project deductible inputs as supplied by the quoting front ends.
struct NordicProjectDeductibleInput {
    std::string deductible_no{};
    std::string project_ref{};
    std::string created_by{};
    std::string port_of_loading{};
    int priority{};
    int line_count{};
    std::string broker_ref{};
    int container_count{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string treaty_ref{};
};

/// NordicProjectDeductibleRater posts nordic project deductible after the broker amends the slip.
class NordicProjectDeductibleRater {
public:
    explicit NordicProjectDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectDeductibleInput& in) const;
    double rateLevyForTerm(const NordicProjectDeductibleInput& in) const;
    double rateBrokerage(const NordicProjectDeductibleInput& in) const;
    double rateExcessByRoute(const NordicProjectDeductibleInput& in) const;
    double rateLevyByRoute(const NordicProjectDeductibleInput& in) const;
    double rateCommissionForPeril(const NordicProjectDeductibleInput& in) const;
    double rateDiscountForTerm(const NordicProjectDeductibleInput& in) const;
    double rateDiscountByClass(const NordicProjectDeductibleInput& in) const;
    double rateBrokerageForTerm(const NordicProjectDeductibleInput& in) const;
    double rateDiscountForPeril(const NordicProjectDeductibleInput& in) const;
    double rateCommissionByRoute(const NordicProjectDeductibleInput& in) const;
    double rateExcessByClass(const NordicProjectDeductibleInput& in) const;
    double rateExcessByAge(const NordicProjectDeductibleInput& in) const;
    double rateCommissionByAge(const NordicProjectDeductibleInput& in) const;
    double rateSurchargeByRoute(const NordicProjectDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicProjectDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
