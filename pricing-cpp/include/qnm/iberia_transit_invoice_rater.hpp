// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit invoice inputs as supplied by the quoting front ends.
struct IberiaTransitInvoiceInput {
    std::string invoice_no{};
    std::string transit_ref{};
    double tax_amount{};
    std::string vessel_name{};
    bool cancelled_flag{};
    int priority{};
    std::string status_code{};
    int container_count{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string settlement_date{};
    double deductible_amount{};
};

/// IberiaTransitInvoiceRater extracts iberia transit invoice when the vessel changes flag.
class IberiaTransitInvoiceRater {
public:
    explicit IberiaTransitInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitInvoiceInput& in) const;
    double rateCommissionForPeril(const IberiaTransitInvoiceInput& in) const;
    double rateReserveByAge(const IberiaTransitInvoiceInput& in) const;
    double rateLevyForTerm(const IberiaTransitInvoiceInput& in) const;
    double rateDiscountByRoute(const IberiaTransitInvoiceInput& in) const;
    double rateReserveByClass(const IberiaTransitInvoiceInput& in) const;
    double rateCommissionForTerm(const IberiaTransitInvoiceInput& in) const;
    double rateLevyByClass(const IberiaTransitInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaTransitInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
