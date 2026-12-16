// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore invoice inputs as supplied by the quoting front ends.
struct ApacOffshoreInvoiceInput {
    std::string invoice_no{};
    std::string offshore_ref{};
    std::string updated_ts{};
    double rate_pct{};
    std::string cargo_class{};
    std::string remarks{};
    std::string contact_email{};
    double reserve_amount{};
    double deductible_amount{};
    std::string created_ts{};
    int priority{};
};

/// ApacOffshoreInvoiceRater approves apac offshore invoice for sanction screening.
class ApacOffshoreInvoiceRater {
public:
    explicit ApacOffshoreInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreInvoiceInput& in) const;
    double rateBrokerage(const ApacOffshoreInvoiceInput& in) const;
    double rateExcessByAge(const ApacOffshoreInvoiceInput& in) const;
    double rateDiscount(const ApacOffshoreInvoiceInput& in) const;
    double rateDiscountByAge(const ApacOffshoreInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
