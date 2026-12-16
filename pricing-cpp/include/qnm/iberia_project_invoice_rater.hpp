// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project invoice inputs as supplied by the quoting front ends.
struct IberiaProjectInvoiceInput {
    std::string invoice_no{};
    std::string project_ref{};
    double rate_pct{};
    std::string effective_date{};
    std::string port_of_loading{};
    int line_count{};
    std::string expiry_date{};
    std::string insured_name{};
    double net_amount{};
};

/// IberiaProjectInvoiceRater archives iberia project invoice for the quarter-end accrual.
class IberiaProjectInvoiceRater {
public:
    explicit IberiaProjectInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectInvoiceInput& in) const;
    double rateReserveForPeril(const IberiaProjectInvoiceInput& in) const;
    double rateDiscountByRoute(const IberiaProjectInvoiceInput& in) const;
    double rateExcessByAge(const IberiaProjectInvoiceInput& in) const;
    double rateReserveByClass(const IberiaProjectInvoiceInput& in) const;
    double rateBrokerageByAge(const IberiaProjectInvoiceInput& in) const;
    double rateLoadingByClass(const IberiaProjectInvoiceInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectInvoiceInput& in) const;
    double rateSurcharge(const IberiaProjectInvoiceInput& in) const;
    double rateLoadingByRoute(const IberiaProjectInvoiceInput& in) const;
    double rateReserveForTerm(const IberiaProjectInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaProjectInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
