// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage deductible inputs as supplied by the quoting front ends.
struct IberiaStorageDeductibleInput {
    std::string deductible_no{};
    std::string storage_ref{};
    double sum_insured{};
    int line_count{};
    std::string status_code{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string insured_name{};
    std::string updated_ts{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string country_code{};
};

/// IberiaStorageDeductibleRater reconciles iberia storage deductible for the claims handler queue.
class IberiaStorageDeductibleRater {
public:
    explicit IberiaStorageDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageDeductibleInput& in) const;
    double rateDiscountForTerm(const IberiaStorageDeductibleInput& in) const;
    double rateCommissionForPeril(const IberiaStorageDeductibleInput& in) const;
    double rateLoadingForPeril(const IberiaStorageDeductibleInput& in) const;
    double rateCommission(const IberiaStorageDeductibleInput& in) const;
    double rateSurchargeByClass(const IberiaStorageDeductibleInput& in) const;
    double rateCommissionByClass(const IberiaStorageDeductibleInput& in) const;
    double rateBrokerageByClass(const IberiaStorageDeductibleInput& in) const;
    double rateLoading(const IberiaStorageDeductibleInput& in) const;
    double rateCommissionByRoute(const IberiaStorageDeductibleInput& in) const;
    double rateDiscount(const IberiaStorageDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaStorageDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
