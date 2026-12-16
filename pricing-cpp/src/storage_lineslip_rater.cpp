// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageLineslipRater::StorageLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage lineslip");
    }
}

double StorageLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageLineslipRater::baseRate(const StorageLineslipInput& in) const {
    const double rate = lookup("STORAGE_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> StorageLineslipRater::validate(const StorageLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double StorageLineslipRater::rateExcess(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.EXCESS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLineslipRater::rateDiscountByAge(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.DISCOUNTBYAGE", 1.00);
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

double StorageLineslipRater::rateLoadingForTerm(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.LOADINGFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLineslipRater::rateCommissionByAge(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.COMMISSIONBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLineslipRater::rateBrokerageByAge(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.BROKERAGEBYAGE", 1.10);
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

double StorageLineslipRater::rateReserveByAge(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.RESERVEBYAGE", 1.25);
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

double StorageLineslipRater::rateCommissionForPeril(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.COMMISSIONFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLineslipRater::rateReserveForTerm(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.RESERVEFORTERM", 1.10);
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

double StorageLineslipRater::rateExcessByAge(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.EXCESSBYAGE", 0.95);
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

double StorageLineslipRater::rateLevyForPeril(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.LEVYFORPERIL", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLineslipRater::rateSurchargeByAge(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.SURCHARGEBYAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLineslipRater::rateLevyForTerm(const StorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LINESLIP.LEVYFORTERM", 1.25);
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

}  // namespace qnm::pricing
