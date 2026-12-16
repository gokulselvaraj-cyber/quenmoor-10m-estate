// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageCommissionRater::IberiaStorageCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage commission");
    }
}

double IberiaStorageCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageCommissionRater::baseRate(const IberiaStorageCommissionInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_COMMISSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaStorageCommissionRater::validate(const IberiaStorageCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaStorageCommissionRater::rateDiscountByRoute(const IberiaStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COMMISSION.DISCOUNTBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCommissionRater::rateExcessByAge(const IberiaStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COMMISSION.EXCESSBYAGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCommissionRater::rateLoadingByRoute(const IberiaStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COMMISSION.LOADINGBYROUTE", 1.25);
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

double IberiaStorageCommissionRater::rateReserveForPeril(const IberiaStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COMMISSION.RESERVEFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCommissionRater::rateLevyByAge(const IberiaStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COMMISSION.LEVYBYAGE", 0.85);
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

double IberiaStorageCommissionRater::rateCommission(const IberiaStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COMMISSION.COMMISSION", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCommissionRater::rateSurchargeForPeril(const IberiaStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COMMISSION.SURCHARGEFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCommissionRater::rateDiscount(const IberiaStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_COMMISSION.DISCOUNT", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
