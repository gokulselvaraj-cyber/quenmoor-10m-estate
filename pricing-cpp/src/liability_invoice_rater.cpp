// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_invoice_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityInvoiceRater::LiabilityInvoiceRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability invoice");
    }
}

double LiabilityInvoiceRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityInvoiceRater::baseRate(const LiabilityInvoiceInput& in) const {
    const double rate = lookup("LIABILITY_INVOICE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> LiabilityInvoiceRater::validate(const LiabilityInvoiceInput& in) const {
    std::vector<std::string> problems;
    if (in.invoice_no.empty()) problems.emplace_back("invoice no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double LiabilityInvoiceRater::rateCommissionByAge(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.COMMISSIONBYAGE", 0.95);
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

double LiabilityInvoiceRater::rateLoadingByRoute(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.LOADINGBYROUTE", 1.10);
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

double LiabilityInvoiceRater::rateExcessForPeril(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.EXCESSFORPERIL", 1.00);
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

double LiabilityInvoiceRater::rateDiscount(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.DISCOUNT", 1.00);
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

double LiabilityInvoiceRater::rateDiscountForPeril(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.DISCOUNTFORPERIL", 0.85);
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

double LiabilityInvoiceRater::rateSurchargeByAge(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.SURCHARGEBYAGE", 1.00);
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

double LiabilityInvoiceRater::rateSurchargeByRoute(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.SURCHARGEBYROUTE", 1.10);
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

double LiabilityInvoiceRater::rateLoadingByAge(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.LOADINGBYAGE", 1.25);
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

double LiabilityInvoiceRater::rateLoadingForTerm(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.LOADINGFORTERM", 0.95);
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

double LiabilityInvoiceRater::rateLevyForPeril(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.LEVYFORPERIL", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityInvoiceRater::rateLevyByRoute(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.LEVYBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityInvoiceRater::rateDiscountForTerm(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.DISCOUNTFORTERM", 1.25);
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

double LiabilityInvoiceRater::rateLevyByAge(const LiabilityInvoiceInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INVOICE.LEVYBYAGE", 1.10);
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

}  // namespace qnm::pricing
