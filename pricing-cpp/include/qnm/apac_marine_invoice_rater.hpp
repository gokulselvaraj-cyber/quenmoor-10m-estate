// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine invoice inputs as supplied by the quoting front ends.
struct ApacMarineInvoiceInput {
    std::string invoice_no{};
    std::string marine_ref{};
    std::string contact_email{};
    std::string created_ts{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    int line_count{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string currency_code{};
    std::string created_by{};
};

/// ApacMarineInvoiceRater loads apac marine invoice so finance can reconcile.
class ApacMarineInvoiceRater {
public:
    explicit ApacMarineInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineInvoiceInput& in) const;
    double rateBrokerageByRoute(const ApacMarineInvoiceInput& in) const;
    double rateReserveByRoute(const ApacMarineInvoiceInput& in) const;
    double rateSurchargeByAge(const ApacMarineInvoiceInput& in) const;
    double rateReserveByClass(const ApacMarineInvoiceInput& in) const;
    double rateBrokerageByAge(const ApacMarineInvoiceInput& in) const;
    double rateLoadingByRoute(const ApacMarineInvoiceInput& in) const;
    double rateDiscountByRoute(const ApacMarineInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacMarineInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
