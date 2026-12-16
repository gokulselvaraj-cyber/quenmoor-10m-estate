// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore condition inputs as supplied by the quoting front ends.
struct IberiaOffshoreConditionInput {
    std::string condition_no{};
    std::string offshore_ref{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string surveyor_ref{};
    int quantity{};
    bool cancelled_flag{};
};

/// IberiaOffshoreConditionRater approves iberia offshore condition for the monthly bordereau.
class IberiaOffshoreConditionRater {
public:
    explicit IberiaOffshoreConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreConditionInput& in) const;
    double rateDiscount(const IberiaOffshoreConditionInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreConditionInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshoreConditionInput& in) const;
    double rateCommissionForPeril(const IberiaOffshoreConditionInput& in) const;
    double rateLevy(const IberiaOffshoreConditionInput& in) const;
    double rateLevyByAge(const IberiaOffshoreConditionInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
