// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageRetrocessionRater::IberiaStorageRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage retrocession");
    }
}

double IberiaStorageRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageRetrocessionRater::baseRate(const IberiaStorageRetrocessionInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_RETROCESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaStorageRetrocessionRater::validate(const IberiaStorageRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaStorageRetrocessionRater::rateLevyByAge(const IberiaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RETROCESSION.LEVYBYAGE", 0.85);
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

double IberiaStorageRetrocessionRater::rateCommissionByRoute(const IberiaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RETROCESSION.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRetrocessionRater::rateDiscount(const IberiaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RETROCESSION.DISCOUNT", 1.25);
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

double IberiaStorageRetrocessionRater::rateSurchargeByAge(const IberiaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RETROCESSION.SURCHARGEBYAGE", 0.85);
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

double IberiaStorageRetrocessionRater::rateReserveByAge(const IberiaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RETROCESSION.RESERVEBYAGE", 1.25);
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

double IberiaStorageRetrocessionRater::rateDiscountByAge(const IberiaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RETROCESSION.DISCOUNTBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRetrocessionRater::rateBrokerageByClass(const IberiaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RETROCESSION.BROKERAGEBYCLASS", 1.00);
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

double IberiaStorageRetrocessionRater::rateDiscountByClass(const IberiaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RETROCESSION.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
