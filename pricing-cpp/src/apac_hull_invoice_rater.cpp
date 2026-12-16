// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullInvoiceRater::ApacHullInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull invoice");
    }
}

double ApacHullInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullInvoiceRater::baseRate(const ApacHullInvoiceInput& in) const {
    const double rate = lookup("APAC_HULL_INVOICE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacHullInvoiceRater::validate(const ApacHullInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacHullInvoiceRater::rateCommission(const ApacHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INVOICE.COMMISSION", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInvoiceRater::rateReserveByAge(const ApacHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INVOICE.RESERVEBYAGE", 1.25);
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

double ApacHullInvoiceRater::rateReserveByRoute(const ApacHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INVOICE.RESERVEBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInvoiceRater::rateBrokerage(const ApacHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INVOICE.BROKERAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInvoiceRater::rateReserve(const ApacHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INVOICE.RESERVE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInvoiceRater::rateDiscountForPeril(const ApacHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INVOICE.DISCOUNTFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInvoiceRater::rateSurchargeByAge(const ApacHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INVOICE.SURCHARGEBYAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInvoiceRater::rateLevyByRoute(const ApacHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INVOICE.LEVYBYROUTE", 1.10);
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

double ApacHullInvoiceRater::rateLoadingForPeril(const ApacHullInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INVOICE.LOADINGFORPERIL", 1.25);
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

}  // namespace qnm::pricing
