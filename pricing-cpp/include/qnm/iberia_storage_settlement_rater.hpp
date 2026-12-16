// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage settlement inputs as supplied by the quoting front ends.
struct IberiaStorageSettlementInput {
    std::string settlement_no{};
    std::string storage_ref{};
    std::string insured_name{};
    double rate_pct{};
    bool lien_flag{};
    int priority{};
    double deductible_amount{};
    int line_count{};
    std::string surveyor_ref{};
};

/// IberiaStorageSettlementRater archives iberia storage settlement for the quarter-end accrual.
class IberiaStorageSettlementRater {
public:
    explicit IberiaStorageSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageSettlementInput& in) const;
    double rateDiscountByRoute(const IberiaStorageSettlementInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageSettlementInput& in) const;
    double rateLoadingByRoute(const IberiaStorageSettlementInput& in) const;
    double rateSurchargeByAge(const IberiaStorageSettlementInput& in) const;
    double rateDiscountForTerm(const IberiaStorageSettlementInput& in) const;
    double rateCommissionForPeril(const IberiaStorageSettlementInput& in) const;
    double rateBrokerage(const IberiaStorageSettlementInput& in) const;
    double rateLoading(const IberiaStorageSettlementInput& in) const;
    double rateReserve(const IberiaStorageSettlementInput& in) const;
    double rateExcess(const IberiaStorageSettlementInput& in) const;
    double rateExcessByRoute(const IberiaStorageSettlementInput& in) const;
    double rateDiscount(const IberiaStorageSettlementInput& in) const;
    double rateLevyByAge(const IberiaStorageSettlementInput& in) const;
    std::vector<std::string> validate(const IberiaStorageSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
