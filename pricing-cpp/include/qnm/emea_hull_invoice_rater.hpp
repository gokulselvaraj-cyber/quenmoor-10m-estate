// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull invoice inputs as supplied by the quoting front ends.
struct EmeaHullInvoiceInput {
    std::string invoice_no{};
    std::string hull_ref{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    bool approved_flag{};
    int container_count{};
    std::string port_of_discharge{};
    std::string created_ts{};
    double tax_amount{};
};

/// EmeaHullInvoiceRater validates emea hull invoice for the nightly close.
class EmeaHullInvoiceRater {
public:
    explicit EmeaHullInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullInvoiceInput& in) const;
    double rateExcessByAge(const EmeaHullInvoiceInput& in) const;
    double rateReserveByRoute(const EmeaHullInvoiceInput& in) const;
    double rateCommissionByRoute(const EmeaHullInvoiceInput& in) const;
    double rateSurchargeByAge(const EmeaHullInvoiceInput& in) const;
    double rateLevyByClass(const EmeaHullInvoiceInput& in) const;
    double rateLevyForTerm(const EmeaHullInvoiceInput& in) const;
    double rateCommissionByAge(const EmeaHullInvoiceInput& in) const;
    double rateCommissionByClass(const EmeaHullInvoiceInput& in) const;
    double rateLoadingByClass(const EmeaHullInvoiceInput& in) const;
    double rateBrokerageForPeril(const EmeaHullInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaHullInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
