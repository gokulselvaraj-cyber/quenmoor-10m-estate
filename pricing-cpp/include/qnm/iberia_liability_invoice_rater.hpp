// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability invoice inputs as supplied by the quoting front ends.
struct IberiaLiabilityInvoiceInput {
    std::string invoice_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string peril_code{};
    double gross_amount{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string currency_code{};
    std::string status_code{};
};

/// IberiaLiabilityInvoiceRater archives iberia liability invoice for the nightly close.
class IberiaLiabilityInvoiceRater {
public:
    explicit IberiaLiabilityInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityInvoiceInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityInvoiceInput& in) const;
    double rateBrokerage(const IberiaLiabilityInvoiceInput& in) const;
    double rateLevyForTerm(const IberiaLiabilityInvoiceInput& in) const;
    double rateLevy(const IberiaLiabilityInvoiceInput& in) const;
    double rateReserveForPeril(const IberiaLiabilityInvoiceInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityInvoiceInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilityInvoiceInput& in) const;
    double rateDiscountByRoute(const IberiaLiabilityInvoiceInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityInvoiceInput& in) const;
    double rateSurchargeByRoute(const IberiaLiabilityInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
