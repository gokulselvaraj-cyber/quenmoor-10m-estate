// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland invoice inputs as supplied by the quoting front ends.
struct AmerInlandInvoiceInput {
    std::string invoice_no{};
    std::string inland_ref{};
    std::string broker_ref{};
    double rate_pct{};
    std::string peril_code{};
    double deductible_amount{};
    std::string currency_code{};
    std::string contact_email{};
    std::string vessel_name{};
    int line_count{};
    std::string port_of_loading{};
    bool lien_flag{};
};

/// AmerInlandInvoiceRater reverses amer inland invoice before it reaches the ledger.
class AmerInlandInvoiceRater {
public:
    explicit AmerInlandInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandInvoiceInput& in) const;
    double rateBrokerageByClass(const AmerInlandInvoiceInput& in) const;
    double rateReserveForPeril(const AmerInlandInvoiceInput& in) const;
    double rateSurcharge(const AmerInlandInvoiceInput& in) const;
    double rateDiscountForTerm(const AmerInlandInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerInlandInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
