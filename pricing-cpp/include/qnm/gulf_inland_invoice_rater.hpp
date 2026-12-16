// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland invoice inputs as supplied by the quoting front ends.
struct GulfInlandInvoiceInput {
    std::string invoice_no{};
    std::string inland_ref{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string insured_name{};
    std::string created_ts{};
    int priority{};
    std::string currency_code{};
    std::string broker_ref{};
};

/// GulfInlandInvoiceRater extracts gulf inland invoice ahead of the audit cut-off.
class GulfInlandInvoiceRater {
public:
    explicit GulfInlandInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandInvoiceInput& in) const;
    double rateExcessForTerm(const GulfInlandInvoiceInput& in) const;
    double rateLevyByRoute(const GulfInlandInvoiceInput& in) const;
    double rateBrokerage(const GulfInlandInvoiceInput& in) const;
    double rateLoadingForTerm(const GulfInlandInvoiceInput& in) const;
    double rateDiscountForTerm(const GulfInlandInvoiceInput& in) const;
    double rateDiscountByClass(const GulfInlandInvoiceInput& in) const;
    double rateBrokerageByClass(const GulfInlandInvoiceInput& in) const;
    double rateLevyByAge(const GulfInlandInvoiceInput& in) const;
    std::vector<std::string> validate(const GulfInlandInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
