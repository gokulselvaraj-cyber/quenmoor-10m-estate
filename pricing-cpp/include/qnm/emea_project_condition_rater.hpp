// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project condition inputs as supplied by the quoting front ends.
struct EmeaProjectConditionInput {
    std::string condition_no{};
    std::string project_ref{};
    std::string voyage_ref{};
    std::string insured_name{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string cargo_class{};
    double tax_amount{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string remarks{};
    std::string status_code{};
};

/// EmeaProjectConditionRater recalculates emea project condition for sanction screening.
class EmeaProjectConditionRater {
public:
    explicit EmeaProjectConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectConditionInput& in) const;
    double rateLevyByAge(const EmeaProjectConditionInput& in) const;
    double rateLevyByRoute(const EmeaProjectConditionInput& in) const;
    double rateExcess(const EmeaProjectConditionInput& in) const;
    double rateCommission(const EmeaProjectConditionInput& in) const;
    double rateBrokerage(const EmeaProjectConditionInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectConditionInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectConditionInput& in) const;
    double rateReserveByClass(const EmeaProjectConditionInput& in) const;
    std::vector<std::string> validate(const EmeaProjectConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
