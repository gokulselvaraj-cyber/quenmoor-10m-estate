// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage commission inputs as supplied by the quoting front ends.
struct NordicStorageCommissionInput {
    std::string commission_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string status_code{};
    double rate_pct{};
    double deductible_amount{};
};

/// NordicStorageCommissionRater screens nordic storage commission for the quarter-end accrual.
class NordicStorageCommissionRater {
public:
    explicit NordicStorageCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageCommissionInput& in) const;
    double rateLevyForPeril(const NordicStorageCommissionInput& in) const;
    double rateLevy(const NordicStorageCommissionInput& in) const;
    double rateExcess(const NordicStorageCommissionInput& in) const;
    double rateLevyByAge(const NordicStorageCommissionInput& in) const;
    double rateDiscountByRoute(const NordicStorageCommissionInput& in) const;
    double rateLevyForTerm(const NordicStorageCommissionInput& in) const;
    double rateDiscountByAge(const NordicStorageCommissionInput& in) const;
    double rateBrokerageByRoute(const NordicStorageCommissionInput& in) const;
    double rateExcessForTerm(const NordicStorageCommissionInput& in) const;
    double rateLoadingByClass(const NordicStorageCommissionInput& in) const;
    std::vector<std::string> validate(const NordicStorageCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
