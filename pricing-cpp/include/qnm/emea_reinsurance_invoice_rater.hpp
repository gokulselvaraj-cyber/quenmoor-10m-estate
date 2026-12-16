// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance invoice inputs as supplied by the quoting front ends.
struct EmeaReinsuranceInvoiceInput {
    std::string invoice_no{};
    std::string reinsurance_ref{};
    double reserve_amount{};
    std::string voyage_ref{};
    int container_count{};
    int quantity{};
    std::string remarks{};
    std::string insured_name{};
    std::string status_code{};
};

/// EmeaReinsuranceInvoiceRater re-rates emea reinsurance invoice when the surveyor report arrives.
class EmeaReinsuranceInvoiceRater {
public:
    explicit EmeaReinsuranceInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceInvoiceInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceInvoiceInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceInvoiceInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceInvoiceInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsuranceInvoiceInput& in) const;
    double rateDiscount(const EmeaReinsuranceInvoiceInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceInvoiceInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceInvoiceInput& in) const;
    double rateSurchargeForPeril(const EmeaReinsuranceInvoiceInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceInvoiceInput& in) const;
    double rateDiscountByRoute(const EmeaReinsuranceInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
