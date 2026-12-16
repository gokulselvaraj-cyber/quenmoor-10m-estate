// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit invoice inputs as supplied by the quoting front ends.
struct AmerTransitInvoiceInput {
    std::string invoice_no{};
    std::string transit_ref{};
    double gross_weight_kg{};
    int line_count{};
    double net_amount{};
    std::string created_by{};
    std::string cargo_class{};
    std::string currency_code{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string country_code{};
};

/// AmerTransitInvoiceRater loads amer transit invoice so finance can reconcile.
class AmerTransitInvoiceRater {
public:
    explicit AmerTransitInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitInvoiceInput& in) const;
    double rateBrokerage(const AmerTransitInvoiceInput& in) const;
    double rateBrokerageForPeril(const AmerTransitInvoiceInput& in) const;
    double rateLoading(const AmerTransitInvoiceInput& in) const;
    double rateExcessForTerm(const AmerTransitInvoiceInput& in) const;
    double rateDiscountForPeril(const AmerTransitInvoiceInput& in) const;
    double rateReserveByRoute(const AmerTransitInvoiceInput& in) const;
    double rateCommissionByClass(const AmerTransitInvoiceInput& in) const;
    double rateLoadingByAge(const AmerTransitInvoiceInput& in) const;
    double rateExcessForPeril(const AmerTransitInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerTransitInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
