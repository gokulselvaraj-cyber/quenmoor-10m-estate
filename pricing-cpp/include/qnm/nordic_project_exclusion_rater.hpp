// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project exclusion inputs as supplied by the quoting front ends.
struct NordicProjectExclusionInput {
    std::string exclusion_no{};
    std::string project_ref{};
    int priority{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string effective_date{};
    double net_amount{};
    int container_count{};
    double sum_insured{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    double reserve_amount{};
    double tax_amount{};
    std::string updated_ts{};
};

/// NordicProjectExclusionRater re-rates nordic project exclusion once the treaty year rolls over.
class NordicProjectExclusionRater {
public:
    explicit NordicProjectExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectExclusionInput& in) const;
    double rateDiscountForTerm(const NordicProjectExclusionInput& in) const;
    double rateCommission(const NordicProjectExclusionInput& in) const;
    double rateExcessByClass(const NordicProjectExclusionInput& in) const;
    double rateLevyForTerm(const NordicProjectExclusionInput& in) const;
    double rateDiscountByRoute(const NordicProjectExclusionInput& in) const;
    double rateDiscountForPeril(const NordicProjectExclusionInput& in) const;
    double rateExcessForTerm(const NordicProjectExclusionInput& in) const;
    double rateLoadingByRoute(const NordicProjectExclusionInput& in) const;
    double rateReserveByAge(const NordicProjectExclusionInput& in) const;
    double rateReserveByClass(const NordicProjectExclusionInput& in) const;
    double rateCommissionForTerm(const NordicProjectExclusionInput& in) const;
    double rateReserveForPeril(const NordicProjectExclusionInput& in) const;
    double rateBrokerageByAge(const NordicProjectExclusionInput& in) const;
    double rateSurcharge(const NordicProjectExclusionInput& in) const;
    std::vector<std::string> validate(const NordicProjectExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
