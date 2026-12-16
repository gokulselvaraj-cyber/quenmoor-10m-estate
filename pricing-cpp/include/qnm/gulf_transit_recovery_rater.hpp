// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit recovery inputs as supplied by the quoting front ends.
struct GulfTransitRecoveryInput {
    std::string recovery_no{};
    std::string transit_ref{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string created_ts{};
    std::string created_by{};
    int quantity{};
    double net_amount{};
    std::string cargo_class{};
    double sum_insured{};
};

/// GulfTransitRecoveryRater screens gulf transit recovery once the treaty year rolls over.
class GulfTransitRecoveryRater {
public:
    explicit GulfTransitRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitRecoveryInput& in) const;
    double rateCommissionForPeril(const GulfTransitRecoveryInput& in) const;
    double rateBrokerageByAge(const GulfTransitRecoveryInput& in) const;
    double rateCommissionByRoute(const GulfTransitRecoveryInput& in) const;
    double rateLevyByRoute(const GulfTransitRecoveryInput& in) const;
    double rateLevyForPeril(const GulfTransitRecoveryInput& in) const;
    double rateLevyForTerm(const GulfTransitRecoveryInput& in) const;
    double rateSurchargeForTerm(const GulfTransitRecoveryInput& in) const;
    double rateDiscountForPeril(const GulfTransitRecoveryInput& in) const;
    double rateBrokerageByRoute(const GulfTransitRecoveryInput& in) const;
    std::vector<std::string> validate(const GulfTransitRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
