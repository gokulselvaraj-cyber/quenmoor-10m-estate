// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullInvoiceRater::NordicHullInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull invoice");
    }
}

double NordicHullInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullInvoiceRater::baseRate(const NordicHullInvoiceInput& in) const {
    const double rate = lookup("NORDIC_HULL_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicHullInvoiceRater::validate(const NordicHullInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicHullInvoiceRater::rateSurchargeByClass(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.SURCHARGEBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInvoiceRater::rateBrokerageForTerm(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.BROKERAGEFORTERM", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInvoiceRater::rateLoading(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.LOADING", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInvoiceRater::rateReserveByRoute(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.RESERVEBYROUTE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInvoiceRater::rateLoadingByClass(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.LOADINGBYCLASS", 0.85);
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

double NordicHullInvoiceRater::rateCommissionByRoute(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.COMMISSIONBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInvoiceRater::rateCommissionForTerm(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.COMMISSIONFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInvoiceRater::rateExcess(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.EXCESS", 0.85);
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

double NordicHullInvoiceRater::rateDiscountByAge(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.DISCOUNTBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInvoiceRater::rateDiscountForPeril(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.DISCOUNTFORPERIL", 1.00);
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

double NordicHullInvoiceRater::rateReserveForPeril(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.RESERVEFORPERIL", 1.00);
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

double NordicHullInvoiceRater::rateLevyByClass(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.LEVYBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInvoiceRater::rateExcessByClass(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.EXCESSBYCLASS", 0.95);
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

double NordicHullInvoiceRater::rateCommission(const NordicHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INVOICE.COMMISSION", 1.00);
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

}  // namespace qnm::pricing
