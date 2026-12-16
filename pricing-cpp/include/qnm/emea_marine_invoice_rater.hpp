// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine invoice inputs as supplied by the quoting front ends.
struct EmeaMarineInvoiceInput {
    std::string invoice_no{};
    std::string marine_ref{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string vessel_name{};
    std::string peril_code{};
    double reserve_amount{};
};

/// EmeaMarineInvoiceRater posts emea marine invoice after the broker amends the slip.
class EmeaMarineInvoiceRater {
public:
    explicit EmeaMarineInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineInvoiceInput& in) const;
    double rateLevyByRoute(const EmeaMarineInvoiceInput& in) const;
    double rateSurcharge(const EmeaMarineInvoiceInput& in) const;
    double rateBrokerageByAge(const EmeaMarineInvoiceInput& in) const;
    double rateCommissionByClass(const EmeaMarineInvoiceInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineInvoiceInput& in) const;
    double rateLoadingForTerm(const EmeaMarineInvoiceInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineInvoiceInput& in) const;
    double rateExcessForPeril(const EmeaMarineInvoiceInput& in) const;
    double rateDiscountByAge(const EmeaMarineInvoiceInput& in) const;
    double rateReserveForPeril(const EmeaMarineInvoiceInput& in) const;
    double rateCommissionForTerm(const EmeaMarineInvoiceInput& in) const;
    double rateReserveByClass(const EmeaMarineInvoiceInput& in) const;
    double rateBrokerageForPeril(const EmeaMarineInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaMarineInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
