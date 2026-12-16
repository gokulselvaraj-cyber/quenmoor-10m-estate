// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineExcessRater::MarineExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine excess");
    }
}

double MarineExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineExcessRater::baseRate(const MarineExcessInput& in) const {
    const double rate = lookup("MARINE_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> MarineExcessRater::validate(const MarineExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double MarineExcessRater::rateBrokerage(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.BROKERAGE", 0.95);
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

double MarineExcessRater::rateCommissionByAge(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.COMMISSIONBYAGE", 1.10);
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

double MarineExcessRater::rateReserveByAge(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.RESERVEBYAGE", 1.10);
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

double MarineExcessRater::rateDiscountByAge(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.DISCOUNTBYAGE", 1.25);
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

double MarineExcessRater::rateCommissionByClass(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.COMMISSIONBYCLASS", 1.10);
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

double MarineExcessRater::rateCommissionForTerm(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.COMMISSIONFORTERM", 0.95);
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

double MarineExcessRater::rateLoadingByClass(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.LOADINGBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineExcessRater::rateBrokerageByAge(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.BROKERAGEBYAGE", 1.25);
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

double MarineExcessRater::rateSurchargeByRoute(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.SURCHARGEBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineExcessRater::rateLoadingForPeril(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.LOADINGFORPERIL", 0.95);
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

double MarineExcessRater::rateReserveForPeril(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.RESERVEFORPERIL", 0.85);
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

double MarineExcessRater::rateBrokerageByClass(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.BROKERAGEBYCLASS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineExcessRater::rateCommissionByRoute(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.COMMISSIONBYROUTE", 1.25);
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

double MarineExcessRater::rateSurchargeForPeril(const MarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCESS.SURCHARGEFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
