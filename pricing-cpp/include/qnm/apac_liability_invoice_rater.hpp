// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability invoice inputs as supplied by the quoting front ends.
struct ApacLiabilityInvoiceInput {
    std::string invoice_no{};
    std::string liability_ref{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string currency_code{};
    bool approved_flag{};
    double gross_amount{};
};

/// ApacLiabilityInvoiceRater recalculates apac liability invoice for the quarter-end accrual.
class ApacLiabilityInvoiceRater {
public:
    explicit ApacLiabilityInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityInvoiceInput& in) const;
    double rateLoadingByClass(const ApacLiabilityInvoiceInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityInvoiceInput& in) const;
    double rateReserveByRoute(const ApacLiabilityInvoiceInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityInvoiceInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityInvoiceInput& in) const;
    double rateReserve(const ApacLiabilityInvoiceInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityInvoiceInput& in) const;
    double rateDiscountForTerm(const ApacLiabilityInvoiceInput& in) const;
    double rateLevyForPeril(const ApacLiabilityInvoiceInput& in) const;
    double rateExcessForPeril(const ApacLiabilityInvoiceInput& in) const;
    double rateLoadingForPeril(const ApacLiabilityInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
