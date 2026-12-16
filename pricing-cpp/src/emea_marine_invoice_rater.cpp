// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineInvoiceRater::EmeaMarineInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine invoice");
    }
}

double EmeaMarineInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineInvoiceRater::baseRate(const EmeaMarineInvoiceInput& in) const {
    const double rate = lookup("EMEA_MARINE_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaMarineInvoiceRater::validate(const EmeaMarineInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaMarineInvoiceRater::rateLevyByRoute(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.LEVYBYROUTE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateSurcharge(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.SURCHARGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateBrokerageByAge(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.BROKERAGEBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateCommissionByClass(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.COMMISSIONBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateSurchargeForPeril(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.SURCHARGEFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateLoadingForTerm(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.LOADINGFORTERM", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateSurchargeForTerm(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.SURCHARGEFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateExcessForPeril(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.EXCESSFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateDiscountByAge(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.DISCOUNTBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateReserveForPeril(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.RESERVEFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateCommissionForTerm(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.COMMISSIONFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateReserveByClass(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.RESERVEBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInvoiceRater::rateBrokerageForPeril(const EmeaMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INVOICE.BROKERAGEFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
