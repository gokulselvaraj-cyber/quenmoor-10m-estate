// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineInvoiceRater::NordicMarineInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine invoice");
    }
}

double NordicMarineInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineInvoiceRater::baseRate(const NordicMarineInvoiceInput& in) const {
    const double rate = lookup("NORDIC_MARINE_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicMarineInvoiceRater::validate(const NordicMarineInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicMarineInvoiceRater::rateExcessByAge(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.EXCESSBYAGE", 1.10);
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

double NordicMarineInvoiceRater::rateSurchargeByAge(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.SURCHARGEBYAGE", 0.85);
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

double NordicMarineInvoiceRater::rateDiscountByClass(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.DISCOUNTBYCLASS", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInvoiceRater::rateBrokerageByRoute(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.BROKERAGEBYROUTE", 1.25);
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

double NordicMarineInvoiceRater::rateReserveForTerm(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.RESERVEFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInvoiceRater::rateLevyForPeril(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.LEVYFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInvoiceRater::rateReserveByRoute(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.RESERVEBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInvoiceRater::rateDiscountByAge(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.DISCOUNTBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInvoiceRater::rateCommissionByClass(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.COMMISSIONBYCLASS", 1.00);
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

double NordicMarineInvoiceRater::rateDiscountForPeril(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.DISCOUNTFORPERIL", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineInvoiceRater::rateLevy(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.LEVY", 1.25);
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

double NordicMarineInvoiceRater::rateLevyByRoute(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.LEVYBYROUTE", 1.25);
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

double NordicMarineInvoiceRater::rateBrokerageByClass(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.BROKERAGEBYCLASS", 1.25);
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

double NordicMarineInvoiceRater::rateCommissionByRoute(const NordicMarineInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INVOICE.COMMISSIONBYROUTE", 1.25);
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

}  // namespace qnm::pricing
