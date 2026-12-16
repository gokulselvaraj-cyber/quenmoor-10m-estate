// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine invoice inputs as supplied by the quoting front ends.
struct IberiaMarineInvoiceInput {
    std::string invoice_no{};
    std::string marine_ref{};
    std::string cargo_class{};
    std::string expiry_date{};
    double gross_weight_kg{};
    double gross_amount{};
    double sum_insured{};
    std::string peril_code{};
    int quantity{};
    std::string country_code{};
};

/// IberiaMarineInvoiceRater re-rates iberia marine invoice when the surveyor report arrives.
class IberiaMarineInvoiceRater {
public:
    explicit IberiaMarineInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineInvoiceInput& in) const;
    double rateDiscountForTerm(const IberiaMarineInvoiceInput& in) const;
    double rateReserveForTerm(const IberiaMarineInvoiceInput& in) const;
    double rateSurcharge(const IberiaMarineInvoiceInput& in) const;
    double rateCommissionForTerm(const IberiaMarineInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaMarineInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
