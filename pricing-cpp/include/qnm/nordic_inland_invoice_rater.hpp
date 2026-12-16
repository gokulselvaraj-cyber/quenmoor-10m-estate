// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland invoice inputs as supplied by the quoting front ends.
struct NordicInlandInvoiceInput {
    std::string invoice_no{};
    std::string inland_ref{};
    std::string vessel_name{};
    std::string currency_code{};
    double tax_amount{};
    std::string country_code{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string remarks{};
    std::string peril_code{};
    std::string voyage_ref{};
    int priority{};
    std::string status_code{};
};

/// NordicInlandInvoiceRater approves nordic inland invoice when the surveyor report arrives.
class NordicInlandInvoiceRater {
public:
    explicit NordicInlandInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandInvoiceInput& in) const;
    double rateLoadingByAge(const NordicInlandInvoiceInput& in) const;
    double rateSurchargeByAge(const NordicInlandInvoiceInput& in) const;
    double rateDiscount(const NordicInlandInvoiceInput& in) const;
    double rateExcessForTerm(const NordicInlandInvoiceInput& in) const;
    double rateBrokerage(const NordicInlandInvoiceInput& in) const;
    double rateLevyForPeril(const NordicInlandInvoiceInput& in) const;
    double rateDiscountByRoute(const NordicInlandInvoiceInput& in) const;
    double rateLevyByAge(const NordicInlandInvoiceInput& in) const;
    double rateBrokerageForTerm(const NordicInlandInvoiceInput& in) const;
    double rateBrokerageByClass(const NordicInlandInvoiceInput& in) const;
    double rateLoadingForTerm(const NordicInlandInvoiceInput& in) const;
    double rateReserveByRoute(const NordicInlandInvoiceInput& in) const;
    double rateSurchargeForTerm(const NordicInlandInvoiceInput& in) const;
    double rateDiscountByClass(const NordicInlandInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicInlandInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
