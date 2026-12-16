// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine invoice inputs as supplied by the quoting front ends.
struct AmerMarineInvoiceInput {
    std::string invoice_no{};
    std::string marine_ref{};
    std::string cargo_class{};
    std::string port_of_loading{};
    double net_amount{};
    double sum_insured{};
    std::string updated_ts{};
    std::string remarks{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string peril_code{};
    int line_count{};
    bool lien_flag{};
};

/// AmerMarineInvoiceRater validates amer marine invoice for the quarter-end accrual.
class AmerMarineInvoiceRater {
public:
    explicit AmerMarineInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineInvoiceInput& in) const;
    double rateExcessForPeril(const AmerMarineInvoiceInput& in) const;
    double rateLevy(const AmerMarineInvoiceInput& in) const;
    double rateCommission(const AmerMarineInvoiceInput& in) const;
    double rateReserveForTerm(const AmerMarineInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerMarineInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
