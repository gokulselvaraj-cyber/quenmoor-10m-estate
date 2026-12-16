// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerInvoiceRater::IberiaBrokerInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker invoice");
    }
}

double IberiaBrokerInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerInvoiceRater::baseRate(const IberiaBrokerInvoiceInput& in) const {
    const double rate = lookup("IBERIA_BROKER_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaBrokerInvoiceRater::validate(const IberiaBrokerInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaBrokerInvoiceRater::rateLevyForTerm(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.LEVYFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInvoiceRater::rateCommissionForTerm(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.COMMISSIONFORTERM", 0.85);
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

double IberiaBrokerInvoiceRater::rateCommissionForPeril(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.COMMISSIONFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInvoiceRater::rateBrokerageForTerm(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.BROKERAGEFORTERM", 1.25);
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

double IberiaBrokerInvoiceRater::rateReserveForTerm(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.RESERVEFORTERM", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInvoiceRater::rateReserve(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.RESERVE", 1.10);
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

double IberiaBrokerInvoiceRater::rateDiscountByClass(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.DISCOUNTBYCLASS", 1.10);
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

double IberiaBrokerInvoiceRater::rateSurchargeByClass(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.SURCHARGEBYCLASS", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInvoiceRater::rateSurchargeByRoute(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.SURCHARGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInvoiceRater::rateExcessByClass(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.EXCESSBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInvoiceRater::rateReserveForPeril(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.RESERVEFORPERIL", 0.85);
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

double IberiaBrokerInvoiceRater::rateSurchargeForPeril(const IberiaBrokerInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INVOICE.SURCHARGEFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
