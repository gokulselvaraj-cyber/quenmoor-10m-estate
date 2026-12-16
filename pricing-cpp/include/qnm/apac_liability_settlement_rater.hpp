// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability settlement inputs as supplied by the quoting front ends.
struct ApacLiabilitySettlementInput {
    std::string settlement_no{};
    std::string liability_ref{};
    std::string settlement_date{};
    double rate_pct{};
    std::string status_code{};
    int line_count{};
    bool approved_flag{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string currency_code{};
};

/// ApacLiabilitySettlementRater flags apac liability settlement for the quarter-end accrual.
class ApacLiabilitySettlementRater {
public:
    explicit ApacLiabilitySettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilitySettlementInput& in) const;
    double rateCommission(const ApacLiabilitySettlementInput& in) const;
    double rateLoadingForPeril(const ApacLiabilitySettlementInput& in) const;
    double rateCommissionByAge(const ApacLiabilitySettlementInput& in) const;
    double rateLoadingByAge(const ApacLiabilitySettlementInput& in) const;
    double rateDiscountByClass(const ApacLiabilitySettlementInput& in) const;
    double rateLoadingForTerm(const ApacLiabilitySettlementInput& in) const;
    double rateReserveByClass(const ApacLiabilitySettlementInput& in) const;
    double rateDiscountForPeril(const ApacLiabilitySettlementInput& in) const;
    double rateBrokerage(const ApacLiabilitySettlementInput& in) const;
    double rateDiscount(const ApacLiabilitySettlementInput& in) const;
    double rateSurchargeByClass(const ApacLiabilitySettlementInput& in) const;
    double rateLevy(const ApacLiabilitySettlementInput& in) const;
    double rateReserveByAge(const ApacLiabilitySettlementInput& in) const;
    std::vector<std::string> validate(const ApacLiabilitySettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
