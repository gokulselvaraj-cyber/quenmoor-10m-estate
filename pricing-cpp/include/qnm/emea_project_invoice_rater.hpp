// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project invoice inputs as supplied by the quoting front ends.
struct EmeaProjectInvoiceInput {
    std::string invoice_no{};
    std::string project_ref{};
    std::string effective_date{};
    std::string contact_email{};
    int container_count{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string status_code{};
    bool lien_flag{};
    double deductible_amount{};
    double rate_pct{};
    std::string insured_name{};
    int priority{};
};

/// EmeaProjectInvoiceRater approves emea project invoice for the quarter-end accrual.
class EmeaProjectInvoiceRater {
public:
    explicit EmeaProjectInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectInvoiceInput& in) const;
    double rateLevy(const EmeaProjectInvoiceInput& in) const;
    double rateExcessByAge(const EmeaProjectInvoiceInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectInvoiceInput& in) const;
    double rateReserveByClass(const EmeaProjectInvoiceInput& in) const;
    double rateLevyByRoute(const EmeaProjectInvoiceInput& in) const;
    double rateSurchargeByAge(const EmeaProjectInvoiceInput& in) const;
    double rateExcessForPeril(const EmeaProjectInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaProjectInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
