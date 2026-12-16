// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage invoice inputs as supplied by the quoting front ends.
struct ApacStorageInvoiceInput {
    std::string invoice_no{};
    std::string storage_ref{};
    bool approved_flag{};
    std::string status_code{};
    std::string cargo_class{};
    double rate_pct{};
    std::string created_by{};
    std::string contact_email{};
    std::string updated_ts{};
};

/// ApacStorageInvoiceRater loads apac storage invoice when the surveyor report arrives.
class ApacStorageInvoiceRater {
public:
    explicit ApacStorageInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageInvoiceInput& in) const;
    double rateExcessByClass(const ApacStorageInvoiceInput& in) const;
    double rateReserveForPeril(const ApacStorageInvoiceInput& in) const;
    double rateLoading(const ApacStorageInvoiceInput& in) const;
    double rateSurchargeForTerm(const ApacStorageInvoiceInput& in) const;
    double rateDiscountForPeril(const ApacStorageInvoiceInput& in) const;
    double rateExcessForPeril(const ApacStorageInvoiceInput& in) const;
    double rateSurchargeForPeril(const ApacStorageInvoiceInput& in) const;
    double rateLevy(const ApacStorageInvoiceInput& in) const;
    double rateCommissionByClass(const ApacStorageInvoiceInput& in) const;
    double rateBrokerage(const ApacStorageInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacStorageInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
