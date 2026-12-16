// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandInvoiceRater::InlandInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland invoice");
    }
}

double InlandInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandInvoiceRater::baseRate(const InlandInvoiceInput& in) const {
    const double rate = lookup("INLAND_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> InlandInvoiceRater::validate(const InlandInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double InlandInvoiceRater::rateExcessByAge(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.EXCESSBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInvoiceRater::rateDiscountByClass(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.DISCOUNTBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInvoiceRater::rateLevyByRoute(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.LEVYBYROUTE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInvoiceRater::rateExcessForTerm(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.EXCESSFORTERM", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInvoiceRater::rateBrokerageByClass(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.BROKERAGEBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInvoiceRater::rateExcessForPeril(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.EXCESSFORPERIL", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInvoiceRater::rateReserveByRoute(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.RESERVEBYROUTE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInvoiceRater::rateSurchargeByClass(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.SURCHARGEBYCLASS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInvoiceRater::rateSurchargeByAge(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.SURCHARGEBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInvoiceRater::rateCommissionByAge(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.COMMISSIONBYAGE", 1.10);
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

double InlandInvoiceRater::rateSurchargeForPeril(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.SURCHARGEFORPERIL", 1.10);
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

double InlandInvoiceRater::rateLoadingByAge(const InlandInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INVOICE.LOADINGBYAGE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
