// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project invoice inputs as supplied by the quoting front ends.
struct NordicProjectInvoiceInput {
    std::string invoice_no{};
    std::string project_ref{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string cargo_class{};
    int line_count{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string broker_ref{};
    double deductible_amount{};
};

/// NordicProjectInvoiceRater posts nordic project invoice for the nightly close.
class NordicProjectInvoiceRater {
public:
    explicit NordicProjectInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectInvoiceInput& in) const;
    double rateLoadingByRoute(const NordicProjectInvoiceInput& in) const;
    double rateSurchargeByClass(const NordicProjectInvoiceInput& in) const;
    double rateLoadingByClass(const NordicProjectInvoiceInput& in) const;
    double rateDiscountForTerm(const NordicProjectInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicProjectInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
