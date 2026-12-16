// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageInvoiceRater::NordicStorageInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage invoice");
    }
}

double NordicStorageInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageInvoiceRater::baseRate(const NordicStorageInvoiceInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicStorageInvoiceRater::validate(const NordicStorageInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicStorageInvoiceRater::rateSurchargeByRoute(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.SURCHARGEBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInvoiceRater::rateSurchargeByAge(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.SURCHARGEBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInvoiceRater::rateExcessForTerm(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.EXCESSFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInvoiceRater::rateLevy(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.LEVY", 0.85);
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

double NordicStorageInvoiceRater::rateBrokerageByClass(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.BROKERAGEBYCLASS", 1.00);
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

double NordicStorageInvoiceRater::rateLoadingByRoute(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.LOADINGBYROUTE", 0.95);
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

double NordicStorageInvoiceRater::rateBrokerageForPeril(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.BROKERAGEFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInvoiceRater::rateReserveByRoute(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.RESERVEBYROUTE", 1.25);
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

double NordicStorageInvoiceRater::rateDiscount(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.DISCOUNT", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInvoiceRater::rateExcessByAge(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.EXCESSBYAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInvoiceRater::rateCommissionByClass(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.COMMISSIONBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInvoiceRater::rateCommissionByRoute(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.COMMISSIONBYROUTE", 1.10);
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

double NordicStorageInvoiceRater::rateBrokerageForTerm(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.BROKERAGEFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageInvoiceRater::rateSurcharge(const NordicStorageInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INVOICE.SURCHARGE", 1.25);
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

}  // namespace qnm::pricing
