// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project salvage inputs as supplied by the quoting front ends.
struct NordicProjectSalvageInput {
    std::string salvage_no{};
    std::string project_ref{};
    double sum_insured{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string settlement_date{};
    double net_amount{};
    std::string country_code{};
    int line_count{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string currency_code{};
};

/// NordicProjectSalvageRater enriches nordic project salvage when the surveyor report arrives.
class NordicProjectSalvageRater {
public:
    explicit NordicProjectSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectSalvageInput& in) const;
    double rateLevyForTerm(const NordicProjectSalvageInput& in) const;
    double rateDiscount(const NordicProjectSalvageInput& in) const;
    double rateBrokerageForPeril(const NordicProjectSalvageInput& in) const;
    double rateLevyByAge(const NordicProjectSalvageInput& in) const;
    double rateSurchargeByClass(const NordicProjectSalvageInput& in) const;
    double rateBrokerage(const NordicProjectSalvageInput& in) const;
    double rateBrokerageByClass(const NordicProjectSalvageInput& in) const;
    double rateCommission(const NordicProjectSalvageInput& in) const;
    double rateCommissionForPeril(const NordicProjectSalvageInput& in) const;
    std::vector<std::string> validate(const NordicProjectSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
