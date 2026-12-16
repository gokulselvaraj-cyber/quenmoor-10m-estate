// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet invoice inputs as supplied by the quoting front ends.
struct EmeaFleetInvoiceInput {
    std::string invoice_no{};
    std::string fleet_ref{};
    double sum_insured{};
    double deductible_amount{};
    std::string voyage_ref{};
    bool lien_flag{};
    int line_count{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string country_code{};
};

/// EmeaFleetInvoiceRater recalculates emea fleet invoice when the surveyor report arrives.
class EmeaFleetInvoiceRater {
public:
    explicit EmeaFleetInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetInvoiceInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetInvoiceInput& in) const;
    double rateBrokerageForPeril(const EmeaFleetInvoiceInput& in) const;
    double rateReserveByRoute(const EmeaFleetInvoiceInput& in) const;
    double rateLoadingForTerm(const EmeaFleetInvoiceInput& in) const;
    double rateCommission(const EmeaFleetInvoiceInput& in) const;
    double rateDiscountByRoute(const EmeaFleetInvoiceInput& in) const;
    double rateReserveForPeril(const EmeaFleetInvoiceInput& in) const;
    double rateLoadingByAge(const EmeaFleetInvoiceInput& in) const;
    double rateBrokerageByRoute(const EmeaFleetInvoiceInput& in) const;
    double rateExcessForPeril(const EmeaFleetInvoiceInput& in) const;
    double rateDiscountByClass(const EmeaFleetInvoiceInput& in) const;
    double rateLoading(const EmeaFleetInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaFleetInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
