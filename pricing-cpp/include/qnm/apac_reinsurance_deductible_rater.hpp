// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance deductible inputs as supplied by the quoting front ends.
struct ApacReinsuranceDeductibleInput {
    std::string deductible_no{};
    std::string reinsurance_ref{};
    double reserve_amount{};
    bool approved_flag{};
    double sum_insured{};
    double tax_amount{};
    std::string created_by{};
    std::string cargo_class{};
    int quantity{};
    std::string effective_date{};
    std::string vessel_name{};
};

/// ApacReinsuranceDeductibleRater recalculates apac reinsurance deductible so finance can reconcile.
class ApacReinsuranceDeductibleRater {
public:
    explicit ApacReinsuranceDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceDeductibleInput& in) const;
    double rateLoadingByAge(const ApacReinsuranceDeductibleInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceDeductibleInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceDeductibleInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceDeductibleInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
