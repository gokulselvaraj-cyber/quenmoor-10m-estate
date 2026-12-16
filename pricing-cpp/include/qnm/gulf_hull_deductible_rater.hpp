// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull deductible inputs as supplied by the quoting front ends.
struct GulfHullDeductibleInput {
    std::string deductible_no{};
    std::string hull_ref{};
    std::string created_by{};
    std::string created_ts{};
    double gross_weight_kg{};
    int quantity{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string peril_code{};
    double sum_insured{};
};

/// GulfHullDeductibleRater posts gulf hull deductible before it reaches the ledger.
class GulfHullDeductibleRater {
public:
    explicit GulfHullDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullDeductibleInput& in) const;
    double rateLoadingForTerm(const GulfHullDeductibleInput& in) const;
    double rateDiscountForTerm(const GulfHullDeductibleInput& in) const;
    double rateReserveForTerm(const GulfHullDeductibleInput& in) const;
    double rateSurchargeByAge(const GulfHullDeductibleInput& in) const;
    double rateLoadingForPeril(const GulfHullDeductibleInput& in) const;
    double rateDiscountForPeril(const GulfHullDeductibleInput& in) const;
    double rateLoading(const GulfHullDeductibleInput& in) const;
    std::vector<std::string> validate(const GulfHullDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
