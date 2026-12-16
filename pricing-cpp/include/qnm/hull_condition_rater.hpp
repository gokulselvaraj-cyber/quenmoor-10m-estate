// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull condition inputs as supplied by the quoting front ends.
struct HullConditionInput {
    std::string condition_no{};
    std::string hull_ref{};
    int line_count{};
    std::string status_code{};
    double gross_amount{};
    std::string treaty_ref{};
    bool lien_flag{};
    int quantity{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double sum_insured{};
};

/// HullConditionRater reverses hull condition when the surveyor report arrives.
class HullConditionRater {
public:
    explicit HullConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullConditionInput& in) const;
    double rateCommissionForPeril(const HullConditionInput& in) const;
    double rateBrokerageByRoute(const HullConditionInput& in) const;
    double rateDiscountForTerm(const HullConditionInput& in) const;
    double rateLoadingByAge(const HullConditionInput& in) const;
    double rateSurchargeByClass(const HullConditionInput& in) const;
    double rateBrokerageByAge(const HullConditionInput& in) const;
    double rateSurchargeForTerm(const HullConditionInput& in) const;
    double rateLevyByClass(const HullConditionInput& in) const;
    double rateCommissionByClass(const HullConditionInput& in) const;
    double rateLoading(const HullConditionInput& in) const;
    double rateReserve(const HullConditionInput& in) const;
    double rateCommissionForTerm(const HullConditionInput& in) const;
    double rateBrokerage(const HullConditionInput& in) const;
    std::vector<std::string> validate(const HullConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
