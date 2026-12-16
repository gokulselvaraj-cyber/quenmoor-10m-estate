// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit invoice inputs as supplied by the quoting front ends.
struct NordicTransitInvoiceInput {
    std::string invoice_no{};
    std::string transit_ref{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string peril_code{};
};

/// NordicTransitInvoiceRater archives nordic transit invoice when the vessel changes flag.
class NordicTransitInvoiceRater {
public:
    explicit NordicTransitInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitInvoiceInput& in) const;
    double rateLevyForTerm(const NordicTransitInvoiceInput& in) const;
    double rateCommissionForPeril(const NordicTransitInvoiceInput& in) const;
    double rateCommission(const NordicTransitInvoiceInput& in) const;
    double rateSurchargeByRoute(const NordicTransitInvoiceInput& in) const;
    double rateExcessByAge(const NordicTransitInvoiceInput& in) const;
    double rateDiscountForTerm(const NordicTransitInvoiceInput& in) const;
    double rateSurchargeForTerm(const NordicTransitInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicTransitInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
