// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StoragePerilRater::StoragePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage peril");
    }
}

double StoragePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StoragePerilRater::baseRate(const StoragePerilInput& in) const {
    const double rate = lookup("STORAGE_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> StoragePerilRater::validate(const StoragePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double StoragePerilRater::rateBrokerageByRoute(const StoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PERIL.BROKERAGEBYROUTE", 1.25);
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

double StoragePerilRater::rateDiscountForTerm(const StoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PERIL.DISCOUNTFORTERM", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePerilRater::rateLoadingForTerm(const StoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PERIL.LOADINGFORTERM", 0.85);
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

double StoragePerilRater::rateLevy(const StoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PERIL.LEVY", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePerilRater::rateReserveByAge(const StoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PERIL.RESERVEBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePerilRater::rateDiscountByRoute(const StoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PERIL.DISCOUNTBYROUTE", 0.85);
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

double StoragePerilRater::rateSurchargeByRoute(const StoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PERIL.SURCHARGEBYROUTE", 1.10);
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

double StoragePerilRater::rateDiscount(const StoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PERIL.DISCOUNT", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePerilRater::rateSurcharge(const StoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PERIL.SURCHARGE", 1.00);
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

double StoragePerilRater::rateLevyByRoute(const StoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PERIL.LEVYBYROUTE", 0.95);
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

}  // namespace qnm::pricing
