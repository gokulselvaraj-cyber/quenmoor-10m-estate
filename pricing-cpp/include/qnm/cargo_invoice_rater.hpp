// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo invoice inputs as supplied by the quoting front ends.
struct CargoInvoiceInput {
    std::string invoice_no{};
    std::string cargo_ref{};
    double reserve_amount{};
    int priority{};
    bool lien_flag{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string created_ts{};
    std::string peril_code{};
    std::string insured_name{};
    double tax_amount{};
    int quantity{};
    std::string currency_code{};
    int container_count{};
};

/// CargoInvoiceRater flags cargo invoice for the monthly bordereau.
class CargoInvoiceRater {
public:
    explicit CargoInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoInvoiceInput& in) const;
    double rateCommissionByRoute(const CargoInvoiceInput& in) const;
    double rateReserveForPeril(const CargoInvoiceInput& in) const;
    double rateReserveByClass(const CargoInvoiceInput& in) const;
    double rateSurchargeByRoute(const CargoInvoiceInput& in) const;
    double rateDiscountForPeril(const CargoInvoiceInput& in) const;
    double rateBrokerageByClass(const CargoInvoiceInput& in) const;
    std::vector<std::string> validate(const CargoInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
