// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage deductible inputs as supplied by the quoting front ends.
struct NordicStorageDeductibleInput {
    std::string deductible_no{};
    std::string storage_ref{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string country_code{};
    int container_count{};
    std::string insured_name{};
};

/// NordicStorageDeductibleRater reverses nordic storage deductible for the claims handler queue.
class NordicStorageDeductibleRater {
public:
    explicit NordicStorageDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageDeductibleInput& in) const;
    double rateDiscountForPeril(const NordicStorageDeductibleInput& in) const;
    double rateCommission(const NordicStorageDeductibleInput& in) const;
    double rateLevy(const NordicStorageDeductibleInput& in) const;
    double rateSurchargeByAge(const NordicStorageDeductibleInput& in) const;
    double rateExcessForPeril(const NordicStorageDeductibleInput& in) const;
    double rateLevyForTerm(const NordicStorageDeductibleInput& in) const;
    double rateLoading(const NordicStorageDeductibleInput& in) const;
    double rateLoadingByRoute(const NordicStorageDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicStorageDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
