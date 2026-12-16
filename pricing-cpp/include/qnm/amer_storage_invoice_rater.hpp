// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage invoice inputs as supplied by the quoting front ends.
struct AmerStorageInvoiceInput {
    std::string invoice_no{};
    std::string storage_ref{};
    std::string peril_code{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string port_of_discharge{};
    int line_count{};
    double gross_amount{};
    double tax_amount{};
    double net_amount{};
};

/// AmerStorageInvoiceRater enriches amer storage invoice when the surveyor report arrives.
class AmerStorageInvoiceRater {
public:
    explicit AmerStorageInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageInvoiceInput& in) const;
    double rateBrokerageForPeril(const AmerStorageInvoiceInput& in) const;
    double rateReserveByClass(const AmerStorageInvoiceInput& in) const;
    double rateReserveByAge(const AmerStorageInvoiceInput& in) const;
    double rateBrokerageForTerm(const AmerStorageInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerStorageInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
