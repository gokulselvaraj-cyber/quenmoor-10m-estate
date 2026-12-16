// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageTreatyRater::StorageTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage treaty");
    }
}

double StorageTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageTreatyRater::baseRate(const StorageTreatyInput& in) const {
    const double rate = lookup("STORAGE_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> StorageTreatyRater::validate(const StorageTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double StorageTreatyRater::rateSurchargeByAge(const StorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TREATY.SURCHARGEBYAGE", 1.00);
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

double StorageTreatyRater::rateDiscountByAge(const StorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TREATY.DISCOUNTBYAGE", 1.10);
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

double StorageTreatyRater::rateSurchargeForTerm(const StorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TREATY.SURCHARGEFORTERM", 0.95);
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

double StorageTreatyRater::rateLevy(const StorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TREATY.LEVY", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageTreatyRater::rateSurchargeByClass(const StorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TREATY.SURCHARGEBYCLASS", 1.10);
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

double StorageTreatyRater::rateCommissionForPeril(const StorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TREATY.COMMISSIONFORPERIL", 1.10);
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

double StorageTreatyRater::rateExcessByRoute(const StorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TREATY.EXCESSBYROUTE", 0.85);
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

double StorageTreatyRater::rateBrokerageByAge(const StorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TREATY.BROKERAGEBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageTreatyRater::rateDiscountByRoute(const StorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TREATY.DISCOUNTBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageTreatyRater::rateBrokerageByRoute(const StorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TREATY.BROKERAGEBYROUTE", 1.00);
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
