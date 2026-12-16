// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland invoice inputs as supplied by the quoting front ends.
struct EmeaInlandInvoiceInput {
    std::string invoice_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string created_by{};
    std::string effective_date{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string remarks{};
    bool approved_flag{};
    std::string contact_email{};
};

/// EmeaInlandInvoiceRater archives emea inland invoice for the nightly close.
class EmeaInlandInvoiceRater {
public:
    explicit EmeaInlandInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandInvoiceInput& in) const;
    double rateLoadingByClass(const EmeaInlandInvoiceInput& in) const;
    double rateBrokerageByAge(const EmeaInlandInvoiceInput& in) const;
    double rateSurchargeByClass(const EmeaInlandInvoiceInput& in) const;
    double rateLevyForTerm(const EmeaInlandInvoiceInput& in) const;
    double rateReserve(const EmeaInlandInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaInlandInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
