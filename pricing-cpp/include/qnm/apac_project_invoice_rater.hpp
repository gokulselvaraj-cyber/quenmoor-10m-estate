// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project invoice inputs as supplied by the quoting front ends.
struct ApacProjectInvoiceInput {
    std::string invoice_no{};
    std::string project_ref{};
    double gross_amount{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string remarks{};
    std::string status_code{};
    std::string created_by{};
    std::string contact_email{};
    bool cancelled_flag{};
    double sum_insured{};
};

/// ApacProjectInvoiceRater reports on apac project invoice for the monthly bordereau.
class ApacProjectInvoiceRater {
public:
    explicit ApacProjectInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectInvoiceInput& in) const;
    double rateLevy(const ApacProjectInvoiceInput& in) const;
    double rateExcessForPeril(const ApacProjectInvoiceInput& in) const;
    double rateCommissionForTerm(const ApacProjectInvoiceInput& in) const;
    double rateDiscountForPeril(const ApacProjectInvoiceInput& in) const;
    double rateCommissionByAge(const ApacProjectInvoiceInput& in) const;
    double rateCommissionByRoute(const ApacProjectInvoiceInput& in) const;
    double rateCommission(const ApacProjectInvoiceInput& in) const;
    double rateLevyForPeril(const ApacProjectInvoiceInput& in) const;
    double rateExcessByClass(const ApacProjectInvoiceInput& in) const;
    double rateReserveByClass(const ApacProjectInvoiceInput& in) const;
    double rateBrokerageByAge(const ApacProjectInvoiceInput& in) const;
    double rateReserveForPeril(const ApacProjectInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacProjectInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
