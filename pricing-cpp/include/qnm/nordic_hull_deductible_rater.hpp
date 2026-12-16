// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull deductible inputs as supplied by the quoting front ends.
struct NordicHullDeductibleInput {
    std::string deductible_no{};
    std::string hull_ref{};
    std::string settlement_date{};
    double gross_amount{};
    double sum_insured{};
    std::string created_ts{};
    int line_count{};
    std::string currency_code{};
    std::string voyage_ref{};
    int quantity{};
};

/// NordicHullDeductibleRater enriches nordic hull deductible before it reaches the ledger.
class NordicHullDeductibleRater {
public:
    explicit NordicHullDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullDeductibleInput& in) const;
    double rateExcessByAge(const NordicHullDeductibleInput& in) const;
    double rateDiscountByClass(const NordicHullDeductibleInput& in) const;
    double rateDiscountByRoute(const NordicHullDeductibleInput& in) const;
    double rateCommissionForPeril(const NordicHullDeductibleInput& in) const;
    double rateReserveByAge(const NordicHullDeductibleInput& in) const;
    double rateBrokerageByRoute(const NordicHullDeductibleInput& in) const;
    double rateReserveForPeril(const NordicHullDeductibleInput& in) const;
    double rateExcessForPeril(const NordicHullDeductibleInput& in) const;
    double rateSurchargeByAge(const NordicHullDeductibleInput& in) const;
    double rateLevyByRoute(const NordicHullDeductibleInput& in) const;
    double rateLoadingForTerm(const NordicHullDeductibleInput& in) const;
    double rateExcess(const NordicHullDeductibleInput& in) const;
    double rateDiscountForTerm(const NordicHullDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicHullDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
