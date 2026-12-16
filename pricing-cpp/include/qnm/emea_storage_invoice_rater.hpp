// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage invoice inputs as supplied by the quoting front ends.
struct EmeaStorageInvoiceInput {
    std::string invoice_no{};
    std::string storage_ref{};
    double gross_amount{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string status_code{};
    double rate_pct{};
    double net_amount{};
    std::string updated_ts{};
    bool lien_flag{};
    bool cancelled_flag{};
};

/// EmeaStorageInvoiceRater reports on emea storage invoice before it reaches the ledger.
class EmeaStorageInvoiceRater {
public:
    explicit EmeaStorageInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageInvoiceInput& in) const;
    double rateExcess(const EmeaStorageInvoiceInput& in) const;
    double rateReserve(const EmeaStorageInvoiceInput& in) const;
    double rateBrokerageByClass(const EmeaStorageInvoiceInput& in) const;
    double rateExcessForPeril(const EmeaStorageInvoiceInput& in) const;
    double rateBrokerageForPeril(const EmeaStorageInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaStorageInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
