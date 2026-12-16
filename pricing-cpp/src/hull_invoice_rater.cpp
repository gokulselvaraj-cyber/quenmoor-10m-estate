// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullInvoiceRater::HullInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull invoice");
    }
}

double HullInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullInvoiceRater::baseRate(const HullInvoiceInput& in) const {
    const double rate = lookup("HULL_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> HullInvoiceRater::validate(const HullInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double HullInvoiceRater::rateReserveByRoute(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.RESERVEBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInvoiceRater::rateSurchargeForPeril(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInvoiceRater::rateLoadingForPeril(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.LOADINGFORPERIL", 1.25);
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

double HullInvoiceRater::rateReserveForPeril(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.RESERVEFORPERIL", 1.25);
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

double HullInvoiceRater::rateBrokerageForPeril(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.BROKERAGEFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInvoiceRater::rateLoadingForTerm(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.LOADINGFORTERM", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInvoiceRater::rateExcessByAge(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.EXCESSBYAGE", 1.10);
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

double HullInvoiceRater::rateSurcharge(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.SURCHARGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInvoiceRater::rateLoading(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.LOADING", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInvoiceRater::rateExcessForTerm(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.EXCESSFORTERM", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInvoiceRater::rateExcessByClass(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.EXCESSBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInvoiceRater::rateLevyForTerm(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.LEVYFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInvoiceRater::rateReserveForTerm(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.RESERVEFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInvoiceRater::rateDiscountByRoute(const HullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INVOICE.DISCOUNTBYROUTE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
