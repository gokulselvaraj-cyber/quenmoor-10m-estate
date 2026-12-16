// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageExcessRater::StorageExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage excess");
    }
}

double StorageExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageExcessRater::baseRate(const StorageExcessInput& in) const {
    const double rate = lookup("STORAGE_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> StorageExcessRater::validate(const StorageExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double StorageExcessRater::rateLoading(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.LOADING", 0.85);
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

double StorageExcessRater::rateDiscountForPeril(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.DISCOUNTFORPERIL", 0.95);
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

double StorageExcessRater::rateCommissionForPeril(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.COMMISSIONFORPERIL", 1.25);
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

double StorageExcessRater::rateDiscount(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.DISCOUNT", 1.25);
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

double StorageExcessRater::rateLoadingByClass(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.LOADINGBYCLASS", 1.25);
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

double StorageExcessRater::rateLevyForPeril(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.LEVYFORPERIL", 0.85);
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

double StorageExcessRater::rateCommissionForTerm(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.COMMISSIONFORTERM", 1.10);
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

double StorageExcessRater::rateBrokerageByRoute(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.BROKERAGEBYROUTE", 1.10);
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

double StorageExcessRater::rateExcessByClass(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.EXCESSBYCLASS", 0.85);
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

double StorageExcessRater::rateBrokerageForPeril(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.BROKERAGEFORPERIL", 0.85);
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

double StorageExcessRater::rateSurchargeByClass(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.SURCHARGEBYCLASS", 0.95);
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

double StorageExcessRater::rateBrokerage(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.BROKERAGE", 0.95);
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

double StorageExcessRater::rateExcess(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.EXCESS", 1.00);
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

double StorageExcessRater::rateLevyByRoute(const StorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_EXCESS.LEVYBYROUTE", 1.25);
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

}  // namespace qnm::pricing
