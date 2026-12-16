// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project invoice inputs as supplied by the quoting front ends.
struct AmerProjectInvoiceInput {
    std::string invoice_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    double sum_insured{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string remarks{};
    double rate_pct{};
    std::string updated_ts{};
};

/// AmerProjectInvoiceRater reverses amer project invoice after the broker amends the slip.
class AmerProjectInvoiceRater {
public:
    explicit AmerProjectInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectInvoiceInput& in) const;
    double rateLevyForPeril(const AmerProjectInvoiceInput& in) const;
    double rateReserveForPeril(const AmerProjectInvoiceInput& in) const;
    double rateReserveByClass(const AmerProjectInvoiceInput& in) const;
    double rateCommissionByRoute(const AmerProjectInvoiceInput& in) const;
    double rateSurcharge(const AmerProjectInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerProjectInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
