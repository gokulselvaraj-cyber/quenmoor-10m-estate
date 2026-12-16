// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine invoice inputs as supplied by the quoting front ends.
struct NordicMarineInvoiceInput {
    std::string invoice_no{};
    std::string marine_ref{};
    std::string remarks{};
    int container_count{};
    std::string status_code{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string created_ts{};
    double tax_amount{};
    std::string country_code{};
};

/// NordicMarineInvoiceRater validates nordic marine invoice ahead of the audit cut-off.
class NordicMarineInvoiceRater {
public:
    explicit NordicMarineInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineInvoiceInput& in) const;
    double rateExcessByAge(const NordicMarineInvoiceInput& in) const;
    double rateSurchargeByAge(const NordicMarineInvoiceInput& in) const;
    double rateDiscountByClass(const NordicMarineInvoiceInput& in) const;
    double rateBrokerageByRoute(const NordicMarineInvoiceInput& in) const;
    double rateReserveForTerm(const NordicMarineInvoiceInput& in) const;
    double rateLevyForPeril(const NordicMarineInvoiceInput& in) const;
    double rateReserveByRoute(const NordicMarineInvoiceInput& in) const;
    double rateDiscountByAge(const NordicMarineInvoiceInput& in) const;
    double rateCommissionByClass(const NordicMarineInvoiceInput& in) const;
    double rateDiscountForPeril(const NordicMarineInvoiceInput& in) const;
    double rateLevy(const NordicMarineInvoiceInput& in) const;
    double rateLevyByRoute(const NordicMarineInvoiceInput& in) const;
    double rateBrokerageByClass(const NordicMarineInvoiceInput& in) const;
    double rateCommissionByRoute(const NordicMarineInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicMarineInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
