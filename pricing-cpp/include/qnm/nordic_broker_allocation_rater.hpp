// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker allocation inputs as supplied by the quoting front ends.
struct NordicBrokerAllocationInput {
    std::string allocation_no{};
    std::string broker_ref{};
    std::string insured_name{};
    bool lien_flag{};
    std::string peril_code{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string created_ts{};
};

/// NordicBrokerAllocationRater reverses nordic broker allocation so finance can reconcile.
class NordicBrokerAllocationRater {
public:
    explicit NordicBrokerAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerAllocationInput& in) const;
    double rateBrokerageForTerm(const NordicBrokerAllocationInput& in) const;
    double rateCommissionByRoute(const NordicBrokerAllocationInput& in) const;
    double rateLevyByRoute(const NordicBrokerAllocationInput& in) const;
    double rateReserveByAge(const NordicBrokerAllocationInput& in) const;
    double rateCommissionByClass(const NordicBrokerAllocationInput& in) const;
    double rateLevy(const NordicBrokerAllocationInput& in) const;
    double rateLoadingForPeril(const NordicBrokerAllocationInput& in) const;
    double rateLoading(const NordicBrokerAllocationInput& in) const;
    std::vector<std::string> validate(const NordicBrokerAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
