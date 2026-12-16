// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetInvoiceRater::ApacFleetInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet invoice");
    }
}

double ApacFleetInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetInvoiceRater::baseRate(const ApacFleetInvoiceInput& in) const {
    const double rate = lookup("APAC_FLEET_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacFleetInvoiceRater::validate(const ApacFleetInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacFleetInvoiceRater::rateLevy(const ApacFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INVOICE.LEVY", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInvoiceRater::rateReserveForTerm(const ApacFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INVOICE.RESERVEFORTERM", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInvoiceRater::rateLevyByRoute(const ApacFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INVOICE.LEVYBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInvoiceRater::rateLevyByAge(const ApacFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INVOICE.LEVYBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInvoiceRater::rateBrokerageByClass(const ApacFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INVOICE.BROKERAGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInvoiceRater::rateReserve(const ApacFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INVOICE.RESERVE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInvoiceRater::rateDiscount(const ApacFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INVOICE.DISCOUNT", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInvoiceRater::rateReserveByClass(const ApacFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INVOICE.RESERVEBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInvoiceRater::rateExcessByAge(const ApacFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INVOICE.EXCESSBYAGE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInvoiceRater::rateCommissionByClass(const ApacFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INVOICE.COMMISSIONBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
