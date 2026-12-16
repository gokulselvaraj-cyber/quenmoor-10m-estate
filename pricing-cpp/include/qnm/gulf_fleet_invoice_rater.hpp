// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet invoice inputs as supplied by the quoting front ends.
struct GulfFleetInvoiceInput {
    std::string invoice_no{};
    std::string fleet_ref{};
    std::string expiry_date{};
    double rate_pct{};
    int priority{};
    bool lien_flag{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string vessel_name{};
    std::string contact_email{};
    double gross_weight_kg{};
    double tax_amount{};
    bool approved_flag{};
};

/// GulfFleetInvoiceRater reverses gulf fleet invoice after the broker amends the slip.
class GulfFleetInvoiceRater {
public:
    explicit GulfFleetInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetInvoiceInput& in) const;
    double rateDiscountByRoute(const GulfFleetInvoiceInput& in) const;
    double rateExcessByClass(const GulfFleetInvoiceInput& in) const;
    double rateReserveByAge(const GulfFleetInvoiceInput& in) const;
    double rateLevyForTerm(const GulfFleetInvoiceInput& in) const;
    double rateReserveByClass(const GulfFleetInvoiceInput& in) const;
    double rateLoading(const GulfFleetInvoiceInput& in) const;
    double rateDiscount(const GulfFleetInvoiceInput& in) const;
    double rateExcessByRoute(const GulfFleetInvoiceInput& in) const;
    double rateCommissionByRoute(const GulfFleetInvoiceInput& in) const;
    double rateLevyByClass(const GulfFleetInvoiceInput& in) const;
    double rateDiscountForTerm(const GulfFleetInvoiceInput& in) const;
    std::vector<std::string> validate(const GulfFleetInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
