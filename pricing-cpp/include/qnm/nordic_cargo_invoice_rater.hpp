// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo invoice inputs as supplied by the quoting front ends.
struct NordicCargoInvoiceInput {
    std::string invoice_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string updated_ts{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string contact_email{};
    double gross_amount{};
    int line_count{};
    std::string insured_name{};
    bool approved_flag{};
};

/// NordicCargoInvoiceRater archives nordic cargo invoice for the nightly close.
class NordicCargoInvoiceRater {
public:
    explicit NordicCargoInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoInvoiceInput& in) const;
    double rateSurcharge(const NordicCargoInvoiceInput& in) const;
    double rateExcessForPeril(const NordicCargoInvoiceInput& in) const;
    double rateDiscountByRoute(const NordicCargoInvoiceInput& in) const;
    double rateCommissionForPeril(const NordicCargoInvoiceInput& in) const;
    double rateReserveForTerm(const NordicCargoInvoiceInput& in) const;
    double rateLevyByAge(const NordicCargoInvoiceInput& in) const;
    double rateLoadingForPeril(const NordicCargoInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicCargoInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
