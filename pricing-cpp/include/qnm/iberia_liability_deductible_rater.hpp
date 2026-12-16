// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability deductible inputs as supplied by the quoting front ends.
struct IberiaLiabilityDeductibleInput {
    std::string deductible_no{};
    std::string liability_ref{};
    bool lien_flag{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string status_code{};
    bool approved_flag{};
    double deductible_amount{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string expiry_date{};
    int priority{};
    int line_count{};
};

/// IberiaLiabilityDeductibleRater enriches iberia liability deductible for the claims handler queue.
class IberiaLiabilityDeductibleRater {
public:
    explicit IberiaLiabilityDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityDeductibleInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilityDeductibleInput& in) const;
    double rateReserveForTerm(const IberiaLiabilityDeductibleInput& in) const;
    double rateExcess(const IberiaLiabilityDeductibleInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityDeductibleInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilityDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
