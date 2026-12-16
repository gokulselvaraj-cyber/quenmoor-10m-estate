// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore deductible inputs as supplied by the quoting front ends.
struct EmeaOffshoreDeductibleInput {
    std::string deductible_no{};
    std::string offshore_ref{};
    int quantity{};
    std::string peril_code{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string expiry_date{};
    double sum_insured{};
    double tax_amount{};
};

/// EmeaOffshoreDeductibleRater re-rates emea offshore deductible for the quarter-end accrual.
class EmeaOffshoreDeductibleRater {
public:
    explicit EmeaOffshoreDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreDeductibleInput& in) const;
    double rateExcessByRoute(const EmeaOffshoreDeductibleInput& in) const;
    double rateReserve(const EmeaOffshoreDeductibleInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshoreDeductibleInput& in) const;
    double rateCommissionByRoute(const EmeaOffshoreDeductibleInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
