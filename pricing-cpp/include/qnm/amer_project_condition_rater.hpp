// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project condition inputs as supplied by the quoting front ends.
struct AmerProjectConditionInput {
    std::string condition_no{};
    std::string project_ref{};
    double tax_amount{};
    bool lien_flag{};
    std::string updated_ts{};
    double sum_insured{};
    std::string currency_code{};
    double deductible_amount{};
    int container_count{};
    double reserve_amount{};
    std::string voyage_ref{};
    int priority{};
    std::string port_of_loading{};
    std::string remarks{};
};

/// AmerProjectConditionRater flags amer project condition for the monthly bordereau.
class AmerProjectConditionRater {
public:
    explicit AmerProjectConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectConditionInput& in) const;
    double rateLevyByAge(const AmerProjectConditionInput& in) const;
    double rateSurchargeByRoute(const AmerProjectConditionInput& in) const;
    double rateLoadingByClass(const AmerProjectConditionInput& in) const;
    double rateBrokerageForPeril(const AmerProjectConditionInput& in) const;
    double rateCommissionByAge(const AmerProjectConditionInput& in) const;
    double rateSurchargeByAge(const AmerProjectConditionInput& in) const;
    double rateDiscountForPeril(const AmerProjectConditionInput& in) const;
    std::vector<std::string> validate(const AmerProjectConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
