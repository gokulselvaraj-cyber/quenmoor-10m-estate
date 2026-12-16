// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageLineslipRater::AmerStorageLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage lineslip");
    }
}

double AmerStorageLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageLineslipRater::baseRate(const AmerStorageLineslipInput& in) const {
    const double rate = lookup("AMER_STORAGE_LINESLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerStorageLineslipRater::validate(const AmerStorageLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerStorageLineslipRater::rateReserve(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.RESERVE", 1.10);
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

double AmerStorageLineslipRater::rateSurchargeByRoute(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.SURCHARGEBYROUTE", 0.95);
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

double AmerStorageLineslipRater::rateExcessByRoute(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.EXCESSBYROUTE", 1.25);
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

double AmerStorageLineslipRater::rateDiscountByClass(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.DISCOUNTBYCLASS", 0.85);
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

double AmerStorageLineslipRater::rateReserveByRoute(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.RESERVEBYROUTE", 1.25);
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

double AmerStorageLineslipRater::rateLevy(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.LEVY", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageLineslipRater::rateLevyForTerm(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.LEVYFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageLineslipRater::rateLevyByClass(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.LEVYBYCLASS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageLineslipRater::rateBrokerageByClass(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.BROKERAGEBYCLASS", 1.25);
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

double AmerStorageLineslipRater::rateLevyForPeril(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.LEVYFORPERIL", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageLineslipRater::rateBrokerageForPeril(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.BROKERAGEFORPERIL", 0.95);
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

double AmerStorageLineslipRater::rateCommissionByClass(const AmerStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_LINESLIP.COMMISSIONBYCLASS", 0.95);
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

}  // namespace qnm::pricing
