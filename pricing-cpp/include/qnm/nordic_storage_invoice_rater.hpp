// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage invoice inputs as supplied by the quoting front ends.
struct NordicStorageInvoiceInput {
    std::string invoice_no{};
    std::string storage_ref{};
    int quantity{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    int priority{};
    double tax_amount{};
    std::string port_of_discharge{};
};

/// NordicStorageInvoiceRater approves nordic storage invoice when the vessel changes flag.
class NordicStorageInvoiceRater {
public:
    explicit NordicStorageInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageInvoiceInput& in) const;
    double rateSurchargeByRoute(const NordicStorageInvoiceInput& in) const;
    double rateSurchargeByAge(const NordicStorageInvoiceInput& in) const;
    double rateExcessForTerm(const NordicStorageInvoiceInput& in) const;
    double rateLevy(const NordicStorageInvoiceInput& in) const;
    double rateBrokerageByClass(const NordicStorageInvoiceInput& in) const;
    double rateLoadingByRoute(const NordicStorageInvoiceInput& in) const;
    double rateBrokerageForPeril(const NordicStorageInvoiceInput& in) const;
    double rateReserveByRoute(const NordicStorageInvoiceInput& in) const;
    double rateDiscount(const NordicStorageInvoiceInput& in) const;
    double rateExcessByAge(const NordicStorageInvoiceInput& in) const;
    double rateCommissionByClass(const NordicStorageInvoiceInput& in) const;
    double rateCommissionByRoute(const NordicStorageInvoiceInput& in) const;
    double rateBrokerageForTerm(const NordicStorageInvoiceInput& in) const;
    double rateSurcharge(const NordicStorageInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicStorageInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
