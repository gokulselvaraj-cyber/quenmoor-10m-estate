// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker invoice inputs as supplied by the quoting front ends.
struct EmeaBrokerInvoiceInput {
    std::string invoice_no{};
    std::string broker_ref{};
    std::string cargo_class{};
    double tax_amount{};
    std::string created_by{};
    double net_amount{};
    int container_count{};
    std::string vessel_name{};
    std::string expiry_date{};
    double sum_insured{};
    std::string status_code{};
    int priority{};
    std::string port_of_discharge{};
};

/// EmeaBrokerInvoiceRater enriches emea broker invoice for the nightly close.
class EmeaBrokerInvoiceRater {
public:
    explicit EmeaBrokerInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerInvoiceInput& in) const;
    double rateExcessForTerm(const EmeaBrokerInvoiceInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerInvoiceInput& in) const;
    double rateExcessByClass(const EmeaBrokerInvoiceInput& in) const;
    double rateLoading(const EmeaBrokerInvoiceInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerInvoiceInput& in) const;
    double rateReserveByClass(const EmeaBrokerInvoiceInput& in) const;
    double rateLoadingForPeril(const EmeaBrokerInvoiceInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerInvoiceInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
