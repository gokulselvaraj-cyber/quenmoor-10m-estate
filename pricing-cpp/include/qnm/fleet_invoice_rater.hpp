// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet invoice inputs as supplied by the quoting front ends.
struct FleetInvoiceInput {
    std::string invoice_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    double sum_insured{};
    double gross_amount{};
    bool approved_flag{};
    std::string country_code{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string peril_code{};
    double gross_weight_kg{};
};

/// FleetInvoiceRater validates fleet invoice ahead of the audit cut-off.
class FleetInvoiceRater {
public:
    explicit FleetInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetInvoiceInput& in) const;
    double rateExcessByAge(const FleetInvoiceInput& in) const;
    double rateExcessForPeril(const FleetInvoiceInput& in) const;
    double rateDiscountForPeril(const FleetInvoiceInput& in) const;
    double rateLoadingForTerm(const FleetInvoiceInput& in) const;
    double rateSurchargeByRoute(const FleetInvoiceInput& in) const;
    double rateCommissionByRoute(const FleetInvoiceInput& in) const;
    double rateBrokerage(const FleetInvoiceInput& in) const;
    double rateCommission(const FleetInvoiceInput& in) const;
    double rateReserveByClass(const FleetInvoiceInput& in) const;
    double rateLoadingByAge(const FleetInvoiceInput& in) const;
    double rateCommissionForPeril(const FleetInvoiceInput& in) const;
    std::vector<std::string> validate(const FleetInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
