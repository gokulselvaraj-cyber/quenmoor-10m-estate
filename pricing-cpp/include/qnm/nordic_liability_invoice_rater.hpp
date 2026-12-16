// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability invoice inputs as supplied by the quoting front ends.
struct NordicLiabilityInvoiceInput {
    std::string invoice_no{};
    std::string liability_ref{};
    std::string contact_email{};
    int quantity{};
    double tax_amount{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string created_ts{};
    bool approved_flag{};
};

/// NordicLiabilityInvoiceRater reports on nordic liability invoice when the surveyor report arrives.
class NordicLiabilityInvoiceRater {
public:
    explicit NordicLiabilityInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityInvoiceInput& in) const;
    double rateDiscountByRoute(const NordicLiabilityInvoiceInput& in) const;
    double rateBrokerageForTerm(const NordicLiabilityInvoiceInput& in) const;
    double rateLevyForPeril(const NordicLiabilityInvoiceInput& in) const;
    double rateExcessByAge(const NordicLiabilityInvoiceInput& in) const;
    double rateBrokerageByAge(const NordicLiabilityInvoiceInput& in) const;
    double rateLoadingByClass(const NordicLiabilityInvoiceInput& in) const;
    double rateDiscount(const NordicLiabilityInvoiceInput& in) const;
    double rateExcess(const NordicLiabilityInvoiceInput& in) const;
    double rateBrokerage(const NordicLiabilityInvoiceInput& in) const;
    double rateReserveByClass(const NordicLiabilityInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
