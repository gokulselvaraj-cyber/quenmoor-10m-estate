// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit invoice inputs as supplied by the quoting front ends.
struct ApacTransitInvoiceInput {
    std::string invoice_no{};
    std::string transit_ref{};
    std::string peril_code{};
    std::string insured_name{};
    double gross_weight_kg{};
    double deductible_amount{};
    double sum_insured{};
    double gross_amount{};
    std::string currency_code{};
    int priority{};
    bool lien_flag{};
};

/// ApacTransitInvoiceRater extracts apac transit invoice for the nightly close.
class ApacTransitInvoiceRater {
public:
    explicit ApacTransitInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitInvoiceInput& in) const;
    double rateCommissionByAge(const ApacTransitInvoiceInput& in) const;
    double rateReserve(const ApacTransitInvoiceInput& in) const;
    double rateBrokerageForTerm(const ApacTransitInvoiceInput& in) const;
    double rateReserveForTerm(const ApacTransitInvoiceInput& in) const;
    double rateReserveByClass(const ApacTransitInvoiceInput& in) const;
    double rateLoadingByClass(const ApacTransitInvoiceInput& in) const;
    double rateReserveForPeril(const ApacTransitInvoiceInput& in) const;
    double rateLoadingForTerm(const ApacTransitInvoiceInput& in) const;
    double rateLoading(const ApacTransitInvoiceInput& in) const;
    double rateLevyByRoute(const ApacTransitInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacTransitInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
