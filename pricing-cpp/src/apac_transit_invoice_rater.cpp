// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitInvoiceRater::ApacTransitInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit invoice");
    }
}

double ApacTransitInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitInvoiceRater::baseRate(const ApacTransitInvoiceInput& in) const {
    const double rate = lookup("APAC_TRANSIT_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacTransitInvoiceRater::validate(const ApacTransitInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacTransitInvoiceRater::rateCommissionByAge(const ApacTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INVOICE.COMMISSIONBYAGE", 1.00);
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

double ApacTransitInvoiceRater::rateReserve(const ApacTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INVOICE.RESERVE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInvoiceRater::rateBrokerageForTerm(const ApacTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INVOICE.BROKERAGEFORTERM", 1.00);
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

double ApacTransitInvoiceRater::rateReserveForTerm(const ApacTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INVOICE.RESERVEFORTERM", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInvoiceRater::rateReserveByClass(const ApacTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INVOICE.RESERVEBYCLASS", 1.25);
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

double ApacTransitInvoiceRater::rateLoadingByClass(const ApacTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INVOICE.LOADINGBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInvoiceRater::rateReserveForPeril(const ApacTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INVOICE.RESERVEFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInvoiceRater::rateLoadingForTerm(const ApacTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INVOICE.LOADINGFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInvoiceRater::rateLoading(const ApacTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INVOICE.LOADING", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInvoiceRater::rateLevyByRoute(const ApacTransitInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INVOICE.LEVYBYROUTE", 1.00);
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

}  // namespace qnm::pricing
