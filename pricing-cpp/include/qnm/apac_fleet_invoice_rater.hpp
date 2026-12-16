// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet invoice inputs as supplied by the quoting front ends.
struct ApacFleetInvoiceInput {
    std::string invoice_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    double sum_insured{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string status_code{};
    std::string contact_email{};
    double deductible_amount{};
    std::string insured_name{};
    std::string created_by{};
};

/// ApacFleetInvoiceRater enriches apac fleet invoice for sanction screening.
class ApacFleetInvoiceRater {
public:
    explicit ApacFleetInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetInvoiceInput& in) const;
    double rateLevy(const ApacFleetInvoiceInput& in) const;
    double rateReserveForTerm(const ApacFleetInvoiceInput& in) const;
    double rateLevyByRoute(const ApacFleetInvoiceInput& in) const;
    double rateLevyByAge(const ApacFleetInvoiceInput& in) const;
    double rateBrokerageByClass(const ApacFleetInvoiceInput& in) const;
    double rateReserve(const ApacFleetInvoiceInput& in) const;
    double rateDiscount(const ApacFleetInvoiceInput& in) const;
    double rateReserveByClass(const ApacFleetInvoiceInput& in) const;
    double rateExcessByAge(const ApacFleetInvoiceInput& in) const;
    double rateCommissionByClass(const ApacFleetInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacFleetInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
