// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance invoice inputs as supplied by the quoting front ends.
struct GulfReinsuranceInvoiceInput {
    std::string invoice_no{};
    std::string reinsurance_ref{};
    double deductible_amount{};
    double reserve_amount{};
    int line_count{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string cargo_class{};
    int container_count{};
    std::string status_code{};
    double tax_amount{};
    std::string peril_code{};
};

/// GulfReinsuranceInvoiceRater approves gulf reinsurance invoice after the broker amends the slip.
class GulfReinsuranceInvoiceRater {
public:
    explicit GulfReinsuranceInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceInvoiceInput& in) const;
    double rateExcessByClass(const GulfReinsuranceInvoiceInput& in) const;
    double rateBrokerage(const GulfReinsuranceInvoiceInput& in) const;
    double rateLevyByRoute(const GulfReinsuranceInvoiceInput& in) const;
    double rateLoadingByAge(const GulfReinsuranceInvoiceInput& in) const;
    double rateLoadingForPeril(const GulfReinsuranceInvoiceInput& in) const;
    double rateReserveForPeril(const GulfReinsuranceInvoiceInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
