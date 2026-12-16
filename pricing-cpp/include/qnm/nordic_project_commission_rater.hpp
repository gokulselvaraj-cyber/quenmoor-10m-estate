// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project commission inputs as supplied by the quoting front ends.
struct NordicProjectCommissionInput {
    std::string commission_no{};
    std::string project_ref{};
    std::string effective_date{};
    std::string expiry_date{};
    double sum_insured{};
    std::string treaty_ref{};
    int priority{};
    std::string created_by{};
    double net_amount{};
};

/// NordicProjectCommissionRater enriches nordic project commission when the surveyor report arrives.
class NordicProjectCommissionRater {
public:
    explicit NordicProjectCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectCommissionInput& in) const;
    double rateCommission(const NordicProjectCommissionInput& in) const;
    double rateLevyByRoute(const NordicProjectCommissionInput& in) const;
    double rateExcessByRoute(const NordicProjectCommissionInput& in) const;
    double rateDiscountByClass(const NordicProjectCommissionInput& in) const;
    double rateDiscount(const NordicProjectCommissionInput& in) const;
    double rateDiscountForPeril(const NordicProjectCommissionInput& in) const;
    double rateBrokerageByClass(const NordicProjectCommissionInput& in) const;
    double rateReserveForPeril(const NordicProjectCommissionInput& in) const;
    double rateSurchargeByAge(const NordicProjectCommissionInput& in) const;
    double rateLoading(const NordicProjectCommissionInput& in) const;
    double rateSurchargeForPeril(const NordicProjectCommissionInput& in) const;
    double rateReserveByAge(const NordicProjectCommissionInput& in) const;
    double rateSurcharge(const NordicProjectCommissionInput& in) const;
    std::vector<std::string> validate(const NordicProjectCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
