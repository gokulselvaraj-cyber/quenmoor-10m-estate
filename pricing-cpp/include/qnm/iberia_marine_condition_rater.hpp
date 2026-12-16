// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine condition inputs as supplied by the quoting front ends.
struct IberiaMarineConditionInput {
    std::string condition_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    std::string peril_code{};
    int quantity{};
    double tax_amount{};
    double gross_weight_kg{};
    bool lien_flag{};
    int container_count{};
    double deductible_amount{};
    int priority{};
};

/// IberiaMarineConditionRater allocates iberia marine condition so finance can reconcile.
class IberiaMarineConditionRater {
public:
    explicit IberiaMarineConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineConditionInput& in) const;
    double rateCommissionForPeril(const IberiaMarineConditionInput& in) const;
    double rateLevy(const IberiaMarineConditionInput& in) const;
    double rateSurchargeByAge(const IberiaMarineConditionInput& in) const;
    double rateCommissionByClass(const IberiaMarineConditionInput& in) const;
    double rateBrokerageForTerm(const IberiaMarineConditionInput& in) const;
    double rateLoadingForTerm(const IberiaMarineConditionInput& in) const;
    double rateLevyByClass(const IberiaMarineConditionInput& in) const;
    std::vector<std::string> validate(const IberiaMarineConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
