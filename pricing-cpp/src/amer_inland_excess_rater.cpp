// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandExcessRater::AmerInlandExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland excess");
    }
}

double AmerInlandExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandExcessRater::baseRate(const AmerInlandExcessInput& in) const {
    const double rate = lookup("AMER_INLAND_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerInlandExcessRater::validate(const AmerInlandExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerInlandExcessRater::rateReserveForTerm(const AmerInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCESS.RESERVEFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExcessRater::rateReserveByAge(const AmerInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCESS.RESERVEBYAGE", 1.00);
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

double AmerInlandExcessRater::rateCommissionForPeril(const AmerInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCESS.COMMISSIONFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExcessRater::rateBrokerageByClass(const AmerInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCESS.BROKERAGEBYCLASS", 1.10);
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

double AmerInlandExcessRater::rateBrokerageByRoute(const AmerInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCESS.BROKERAGEBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExcessRater::rateReserve(const AmerInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCESS.RESERVE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExcessRater::rateDiscountForPeril(const AmerInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCESS.DISCOUNTFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandExcessRater::rateBrokerageForTerm(const AmerInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCESS.BROKERAGEFORTERM", 0.85);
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

double AmerInlandExcessRater::rateSurchargeForTerm(const AmerInlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_EXCESS.SURCHARGEFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
