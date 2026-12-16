// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageCessionRater::GulfStorageCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage cession");
    }
}

double GulfStorageCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageCessionRater::baseRate(const GulfStorageCessionInput& in) const {
    const double rate = lookup("GULF_STORAGE_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfStorageCessionRater::validate(const GulfStorageCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfStorageCessionRater::rateLevyByAge(const GulfStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CESSION.LEVYBYAGE", 0.95);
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

double GulfStorageCessionRater::rateCommissionByAge(const GulfStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CESSION.COMMISSIONBYAGE", 0.95);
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

double GulfStorageCessionRater::rateExcess(const GulfStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CESSION.EXCESS", 1.25);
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

double GulfStorageCessionRater::rateBrokerageForPeril(const GulfStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CESSION.BROKERAGEFORPERIL", 1.00);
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

double GulfStorageCessionRater::rateDiscountByClass(const GulfStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CESSION.DISCOUNTBYCLASS", 0.85);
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

double GulfStorageCessionRater::rateSurchargeByRoute(const GulfStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CESSION.SURCHARGEBYROUTE", 1.10);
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

double GulfStorageCessionRater::rateReserveForTerm(const GulfStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CESSION.RESERVEFORTERM", 1.10);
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

double GulfStorageCessionRater::rateReserve(const GulfStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CESSION.RESERVE", 1.00);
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

double GulfStorageCessionRater::rateReserveByAge(const GulfStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CESSION.RESERVEBYAGE", 1.10);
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

double GulfStorageCessionRater::rateLevy(const GulfStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CESSION.LEVY", 1.25);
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

}  // namespace qnm::pricing
