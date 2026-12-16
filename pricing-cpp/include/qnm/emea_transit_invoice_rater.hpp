// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit invoice inputs as supplied by the quoting front ends.
struct EmeaTransitInvoiceInput {
    std::string invoice_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    int container_count{};
    int quantity{};
    std::string vessel_name{};
    int line_count{};
    double reserve_amount{};
    double sum_insured{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    std::string broker_ref{};
};

/// EmeaTransitInvoiceRater flags emea transit invoice when the vessel changes flag.
class EmeaTransitInvoiceRater {
public:
    explicit EmeaTransitInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitInvoiceInput& in) const;
    double rateLoadingByClass(const EmeaTransitInvoiceInput& in) const;
    double rateDiscountByClass(const EmeaTransitInvoiceInput& in) const;
    double rateLevy(const EmeaTransitInvoiceInput& in) const;
    double rateLoadingByRoute(const EmeaTransitInvoiceInput& in) const;
    double rateDiscountByAge(const EmeaTransitInvoiceInput& in) const;
    double rateDiscount(const EmeaTransitInvoiceInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitInvoiceInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaTransitInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
