// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetInvoiceRater::EmeaFleetInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet invoice");
    }
}

double EmeaFleetInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetInvoiceRater::baseRate(const EmeaFleetInvoiceInput& in) const {
    const double rate = lookup("EMEA_FLEET_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaFleetInvoiceRater::validate(const EmeaFleetInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaFleetInvoiceRater::rateSurchargeForTerm(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.SURCHARGEFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInvoiceRater::rateBrokerageForPeril(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.BROKERAGEFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInvoiceRater::rateReserveByRoute(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.RESERVEBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInvoiceRater::rateLoadingForTerm(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.LOADINGFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInvoiceRater::rateCommission(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.COMMISSION", 1.10);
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

double EmeaFleetInvoiceRater::rateDiscountByRoute(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.DISCOUNTBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInvoiceRater::rateReserveForPeril(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.RESERVEFORPERIL", 1.25);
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

double EmeaFleetInvoiceRater::rateLoadingByAge(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.LOADINGBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInvoiceRater::rateBrokerageByRoute(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.BROKERAGEBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInvoiceRater::rateExcessForPeril(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.EXCESSFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInvoiceRater::rateDiscountByClass(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.DISCOUNTBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInvoiceRater::rateLoading(const EmeaFleetInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INVOICE.LOADING", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
