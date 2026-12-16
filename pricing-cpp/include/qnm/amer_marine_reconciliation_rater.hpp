// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine reconciliation inputs as supplied by the quoting front ends.
struct AmerMarineReconciliationInput {
    std::string reconciliation_no{};
    std::string marine_ref{};
    std::string effective_date{};
    bool cancelled_flag{};
    int container_count{};
    double deductible_amount{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string peril_code{};
};

/// AmerMarineReconciliationRater re-rates amer marine reconciliation when the surveyor report arrives.
class AmerMarineReconciliationRater {
public:
    explicit AmerMarineReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineReconciliationInput& in) const;
    double rateBrokerageForPeril(const AmerMarineReconciliationInput& in) const;
    double rateLevy(const AmerMarineReconciliationInput& in) const;
    double rateLevyByAge(const AmerMarineReconciliationInput& in) const;
    double rateLevyForPeril(const AmerMarineReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerMarineReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
