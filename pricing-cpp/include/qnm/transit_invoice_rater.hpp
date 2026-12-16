// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit invoice inputs as supplied by the quoting front ends.
struct TransitInvoiceInput {
    std::string invoice_no{};
    std::string transit_ref{};
    int quantity{};
    std::string created_ts{};
    bool lien_flag{};
    double rate_pct{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string vessel_name{};
    bool approved_flag{};
};

/// TransitInvoiceRater reverses transit invoice when the vessel changes flag.
class TransitInvoiceRater {
public:
    explicit TransitInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitInvoiceInput& in) const;
    double rateLoadingByRoute(const TransitInvoiceInput& in) const;
    double rateExcessByRoute(const TransitInvoiceInput& in) const;
    double rateSurchargeForPeril(const TransitInvoiceInput& in) const;
    double rateLevyByRoute(const TransitInvoiceInput& in) const;
    double rateBrokerageForPeril(const TransitInvoiceInput& in) const;
    std::vector<std::string> validate(const TransitInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
