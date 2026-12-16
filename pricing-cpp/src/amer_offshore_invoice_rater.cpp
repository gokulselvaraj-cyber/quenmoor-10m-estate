// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreInvoiceRater::AmerOffshoreInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore invoice");
    }
}

double AmerOffshoreInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreInvoiceRater::baseRate(const AmerOffshoreInvoiceInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_INVOICE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerOffshoreInvoiceRater::validate(const AmerOffshoreInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerOffshoreInvoiceRater::rateDiscountByAge(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.DISCOUNTBYAGE", 1.10);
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

double AmerOffshoreInvoiceRater::rateCommissionForPeril(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.COMMISSIONFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInvoiceRater::rateExcess(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.EXCESS", 1.25);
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

double AmerOffshoreInvoiceRater::rateSurchargeByClass(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.SURCHARGEBYCLASS", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInvoiceRater::rateSurchargeByRoute(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.SURCHARGEBYROUTE", 0.95);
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

double AmerOffshoreInvoiceRater::rateLoading(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.LOADING", 0.95);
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

double AmerOffshoreInvoiceRater::rateCommissionByClass(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.COMMISSIONBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInvoiceRater::rateExcessForTerm(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.EXCESSFORTERM", 1.00);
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

double AmerOffshoreInvoiceRater::rateLoadingForPeril(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.LOADINGFORPERIL", 0.85);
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

double AmerOffshoreInvoiceRater::rateDiscountForPeril(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.DISCOUNTFORPERIL", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInvoiceRater::rateLevyForPeril(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.LEVYFORPERIL", 0.85);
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

double AmerOffshoreInvoiceRater::rateDiscountByRoute(const AmerOffshoreInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INVOICE.DISCOUNTBYROUTE", 1.25);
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

}  // namespace qnm::pricing
