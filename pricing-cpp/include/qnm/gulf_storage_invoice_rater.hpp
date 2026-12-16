// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage invoice inputs as supplied by the quoting front ends.
struct GulfStorageInvoiceInput {
    std::string invoice_no{};
    std::string storage_ref{};
    int quantity{};
    double deductible_amount{};
    std::string remarks{};
    std::string country_code{};
    std::string vessel_name{};
    std::string contact_email{};
    int priority{};
};

/// GulfStorageInvoiceRater reconciles gulf storage invoice for sanction screening.
class GulfStorageInvoiceRater {
public:
    explicit GulfStorageInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageInvoiceInput& in) const;
    double rateDiscount(const GulfStorageInvoiceInput& in) const;
    double rateLevyByRoute(const GulfStorageInvoiceInput& in) const;
    double rateLoadingForTerm(const GulfStorageInvoiceInput& in) const;
    double rateLoadingByClass(const GulfStorageInvoiceInput& in) const;
    double rateSurchargeByClass(const GulfStorageInvoiceInput& in) const;
    double rateCommissionByClass(const GulfStorageInvoiceInput& in) const;
    double rateReserveByRoute(const GulfStorageInvoiceInput& in) const;
    double rateLoading(const GulfStorageInvoiceInput& in) const;
    std::vector<std::string> validate(const GulfStorageInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
