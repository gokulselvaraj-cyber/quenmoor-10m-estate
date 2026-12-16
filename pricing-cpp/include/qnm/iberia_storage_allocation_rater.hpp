// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage allocation inputs as supplied by the quoting front ends.
struct IberiaStorageAllocationInput {
    std::string allocation_no{};
    std::string storage_ref{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string port_of_discharge{};
    double gross_amount{};
    int container_count{};
    std::string insured_name{};
    bool approved_flag{};
};

/// IberiaStorageAllocationRater flags iberia storage allocation before it reaches the ledger.
class IberiaStorageAllocationRater {
public:
    explicit IberiaStorageAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageAllocationInput& in) const;
    double rateCommissionForTerm(const IberiaStorageAllocationInput& in) const;
    double rateCommissionByAge(const IberiaStorageAllocationInput& in) const;
    double rateSurcharge(const IberiaStorageAllocationInput& in) const;
    double rateCommissionForPeril(const IberiaStorageAllocationInput& in) const;
    double rateSurchargeForPeril(const IberiaStorageAllocationInput& in) const;
    double rateExcessForTerm(const IberiaStorageAllocationInput& in) const;
    double rateSurchargeByAge(const IberiaStorageAllocationInput& in) const;
    double rateBrokerageByAge(const IberiaStorageAllocationInput& in) const;
    double rateLevyByAge(const IberiaStorageAllocationInput& in) const;
    double rateExcessByAge(const IberiaStorageAllocationInput& in) const;
    double rateCommission(const IberiaStorageAllocationInput& in) const;
    double rateLoadingByRoute(const IberiaStorageAllocationInput& in) const;
    double rateSurchargeByClass(const IberiaStorageAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaStorageAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
