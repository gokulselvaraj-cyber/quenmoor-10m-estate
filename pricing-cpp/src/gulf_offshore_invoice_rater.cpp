// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreInvoiceRater::GulfOffshoreInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore invoice");
    }
}

double GulfOffshoreInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreInvoiceRater::baseRate(const GulfOffshoreInvoiceInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_INVOICE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfOffshoreInvoiceRater::validate(const GulfOffshoreInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfOffshoreInvoiceRater::rateBrokerageByRoute(const GulfOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INVOICE.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreInvoiceRater::rateDiscountByAge(const GulfOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INVOICE.DISCOUNTBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreInvoiceRater::rateExcessForPeril(const GulfOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INVOICE.EXCESSFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreInvoiceRater::rateCommissionForPeril(const GulfOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INVOICE.COMMISSIONFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreInvoiceRater::rateReserveForTerm(const GulfOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INVOICE.RESERVEFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreInvoiceRater::rateBrokerageByClass(const GulfOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INVOICE.BROKERAGEBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreInvoiceRater::rateDiscount(const GulfOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INVOICE.DISCOUNT", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreInvoiceRater::rateDiscountByRoute(const GulfOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INVOICE.DISCOUNTBYROUTE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreInvoiceRater::rateDiscountForTerm(const GulfOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INVOICE.DISCOUNTFORTERM", 1.00);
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

double GulfOffshoreInvoiceRater::rateCommissionByClass(const GulfOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INVOICE.COMMISSIONBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreInvoiceRater::rateLoadingByAge(const GulfOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_INVOICE.LOADINGBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
