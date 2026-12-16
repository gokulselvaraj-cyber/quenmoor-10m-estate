// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull invoice inputs as supplied by the quoting front ends.
struct AmerHullInvoiceInput {
    std::string invoice_no{};
    std::string hull_ref{};
    std::string vessel_name{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string effective_date{};
    std::string status_code{};
    std::string remarks{};
    std::string insured_name{};
    double tax_amount{};
    double gross_weight_kg{};
    double reserve_amount{};
};

/// AmerHullInvoiceRater recalculates amer hull invoice when the vessel changes flag.
class AmerHullInvoiceRater {
public:
    explicit AmerHullInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullInvoiceInput& in) const;
    double rateBrokerageForPeril(const AmerHullInvoiceInput& in) const;
    double rateExcessForTerm(const AmerHullInvoiceInput& in) const;
    double rateCommissionByClass(const AmerHullInvoiceInput& in) const;
    double rateBrokerageByClass(const AmerHullInvoiceInput& in) const;
    double rateDiscountForTerm(const AmerHullInvoiceInput& in) const;
    double rateLoadingByClass(const AmerHullInvoiceInput& in) const;
    double rateDiscount(const AmerHullInvoiceInput& in) const;
    double rateBrokerageByRoute(const AmerHullInvoiceInput& in) const;
    double rateExcessByAge(const AmerHullInvoiceInput& in) const;
    double rateCommission(const AmerHullInvoiceInput& in) const;
    double rateBrokerageForTerm(const AmerHullInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerHullInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
