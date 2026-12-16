// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker exclusion inputs as supplied by the quoting front ends.
struct NordicBrokerExclusionInput {
    std::string exclusion_no{};
    std::string broker_ref{};
    double gross_amount{};
    double tax_amount{};
    int quantity{};
    bool approved_flag{};
    std::string effective_date{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string treaty_ref{};
    std::string settlement_date{};
    int container_count{};
};

/// NordicBrokerExclusionRater approves nordic broker exclusion so finance can reconcile.
class NordicBrokerExclusionRater {
public:
    explicit NordicBrokerExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerExclusionInput& in) const;
    double rateExcessByClass(const NordicBrokerExclusionInput& in) const;
    double rateExcessForPeril(const NordicBrokerExclusionInput& in) const;
    double rateBrokerageForPeril(const NordicBrokerExclusionInput& in) const;
    double rateLoadingForTerm(const NordicBrokerExclusionInput& in) const;
    double rateCommissionByRoute(const NordicBrokerExclusionInput& in) const;
    double rateReserve(const NordicBrokerExclusionInput& in) const;
    double rateLoadingByRoute(const NordicBrokerExclusionInput& in) const;
    double rateDiscountByClass(const NordicBrokerExclusionInput& in) const;
    std::vector<std::string> validate(const NordicBrokerExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
