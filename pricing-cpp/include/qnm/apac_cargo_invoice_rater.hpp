// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo invoice inputs as supplied by the quoting front ends.
struct ApacCargoInvoiceInput {
    std::string invoice_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string contact_email{};
    bool cancelled_flag{};
    int quantity{};
    std::string created_by{};
    std::string currency_code{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
};

/// ApacCargoInvoiceRater flags apac cargo invoice for the quarter-end accrual.
class ApacCargoInvoiceRater {
public:
    explicit ApacCargoInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoInvoiceInput& in) const;
    double rateLoadingForTerm(const ApacCargoInvoiceInput& in) const;
    double rateSurchargeByRoute(const ApacCargoInvoiceInput& in) const;
    double rateReserveByAge(const ApacCargoInvoiceInput& in) const;
    double rateLevy(const ApacCargoInvoiceInput& in) const;
    double rateDiscountForTerm(const ApacCargoInvoiceInput& in) const;
    double rateExcess(const ApacCargoInvoiceInput& in) const;
    double rateCommissionForPeril(const ApacCargoInvoiceInput& in) const;
    double rateDiscountByRoute(const ApacCargoInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacCargoInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
