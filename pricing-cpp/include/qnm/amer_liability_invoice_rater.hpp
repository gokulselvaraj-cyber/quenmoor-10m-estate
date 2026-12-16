// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability invoice inputs as supplied by the quoting front ends.
struct AmerLiabilityInvoiceInput {
    std::string invoice_no{};
    std::string liability_ref{};
    std::string contact_email{};
    int line_count{};
    double rate_pct{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string created_ts{};
    std::string created_by{};
    double gross_amount{};
};

/// AmerLiabilityInvoiceRater archives amer liability invoice for the monthly bordereau.
class AmerLiabilityInvoiceRater {
public:
    explicit AmerLiabilityInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityInvoiceInput& in) const;
    double rateReserveForPeril(const AmerLiabilityInvoiceInput& in) const;
    double rateExcessByAge(const AmerLiabilityInvoiceInput& in) const;
    double rateSurcharge(const AmerLiabilityInvoiceInput& in) const;
    double rateCommissionByAge(const AmerLiabilityInvoiceInput& in) const;
    double rateLevy(const AmerLiabilityInvoiceInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
