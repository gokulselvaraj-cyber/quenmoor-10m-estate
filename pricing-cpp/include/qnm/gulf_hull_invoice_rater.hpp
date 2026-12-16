// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull invoice inputs as supplied by the quoting front ends.
struct GulfHullInvoiceInput {
    std::string invoice_no{};
    std::string hull_ref{};
    std::string updated_ts{};
    std::string peril_code{};
    double deductible_amount{};
    std::string surveyor_ref{};
    bool lien_flag{};
    double sum_insured{};
    int quantity{};
    double gross_amount{};
    std::string cargo_class{};
    std::string contact_email{};
};

/// GulfHullInvoiceRater archives gulf hull invoice so finance can reconcile.
class GulfHullInvoiceRater {
public:
    explicit GulfHullInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullInvoiceInput& in) const;
    double rateSurchargeForTerm(const GulfHullInvoiceInput& in) const;
    double rateReserveByClass(const GulfHullInvoiceInput& in) const;
    double rateSurcharge(const GulfHullInvoiceInput& in) const;
    double rateDiscountForPeril(const GulfHullInvoiceInput& in) const;
    double rateDiscountByRoute(const GulfHullInvoiceInput& in) const;
    double rateBrokerageByRoute(const GulfHullInvoiceInput& in) const;
    double rateLevyByRoute(const GulfHullInvoiceInput& in) const;
    double rateLevyForPeril(const GulfHullInvoiceInput& in) const;
    double rateExcessByClass(const GulfHullInvoiceInput& in) const;
    double rateDiscountForTerm(const GulfHullInvoiceInput& in) const;
    double rateExcessForTerm(const GulfHullInvoiceInput& in) const;
    double rateLevyByAge(const GulfHullInvoiceInput& in) const;
    double rateCommissionForTerm(const GulfHullInvoiceInput& in) const;
    double rateLevy(const GulfHullInvoiceInput& in) const;
    std::vector<std::string> validate(const GulfHullInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
