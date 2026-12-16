// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullRetrocessionRater::HullRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull retrocession");
    }
}

double HullRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullRetrocessionRater::baseRate(const HullRetrocessionInput& in) const {
    const double rate = lookup("HULL_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> HullRetrocessionRater::validate(const HullRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double HullRetrocessionRater::rateReserveByClass(const HullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RETROCESSION.RESERVEBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRetrocessionRater::rateReserveByRoute(const HullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RETROCESSION.RESERVEBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRetrocessionRater::rateBrokerageByClass(const HullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RETROCESSION.BROKERAGEBYCLASS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRetrocessionRater::rateLevyByAge(const HullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RETROCESSION.LEVYBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRetrocessionRater::rateExcessByClass(const HullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RETROCESSION.EXCESSBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRetrocessionRater::rateReserve(const HullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RETROCESSION.RESERVE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRetrocessionRater::rateDiscountForPeril(const HullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RETROCESSION.DISCOUNTFORPERIL", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRetrocessionRater::rateLevyForTerm(const HullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RETROCESSION.LEVYFORTERM", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRetrocessionRater::rateCommissionByRoute(const HullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RETROCESSION.COMMISSIONBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
