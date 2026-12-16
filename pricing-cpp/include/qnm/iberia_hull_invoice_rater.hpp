// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull invoice inputs as supplied by the quoting front ends.
struct IberiaHullInvoiceInput {
    std::string invoice_no{};
    std::string hull_ref{};
    std::string country_code{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string peril_code{};
};

/// IberiaHullInvoiceRater loads iberia hull invoice ahead of the audit cut-off.
class IberiaHullInvoiceRater {
public:
    explicit IberiaHullInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullInvoiceInput& in) const;
    double rateBrokerageForTerm(const IberiaHullInvoiceInput& in) const;
    double rateSurchargeByClass(const IberiaHullInvoiceInput& in) const;
    double rateCommissionForTerm(const IberiaHullInvoiceInput& in) const;
    double rateSurcharge(const IberiaHullInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaHullInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
