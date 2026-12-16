// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceInvoiceRater::EmeaReinsuranceInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance invoice");
    }
}

double EmeaReinsuranceInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceInvoiceRater::baseRate(const EmeaReinsuranceInvoiceInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceInvoiceRater::validate(const EmeaReinsuranceInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaReinsuranceInvoiceRater::rateBrokerageByAge(const EmeaReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INVOICE.BROKERAGEBYAGE", 0.85);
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

double EmeaReinsuranceInvoiceRater::rateLevyByClass(const EmeaReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INVOICE.LEVYBYCLASS", 1.00);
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

double EmeaReinsuranceInvoiceRater::rateReserveForPeril(const EmeaReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INVOICE.RESERVEFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInvoiceRater::rateSurchargeForTerm(const EmeaReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INVOICE.SURCHARGEFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInvoiceRater::rateDiscount(const EmeaReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INVOICE.DISCOUNT", 1.25);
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

double EmeaReinsuranceInvoiceRater::rateDiscountByClass(const EmeaReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INVOICE.DISCOUNTBYCLASS", 0.85);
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

double EmeaReinsuranceInvoiceRater::rateExcessByRoute(const EmeaReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INVOICE.EXCESSBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInvoiceRater::rateSurchargeForPeril(const EmeaReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INVOICE.SURCHARGEFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInvoiceRater::rateDiscountForPeril(const EmeaReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INVOICE.DISCOUNTFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInvoiceRater::rateDiscountByRoute(const EmeaReinsuranceInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INVOICE.DISCOUNTBYROUTE", 1.10);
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

}  // namespace qnm::pricing
