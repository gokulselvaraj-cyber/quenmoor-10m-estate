// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetTreatyRater::AmerFleetTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet treaty");
    }
}

double AmerFleetTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetTreatyRater::baseRate(const AmerFleetTreatyInput& in) const {
    const double rate = lookup("AMER_FLEET_TREATY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerFleetTreatyRater::validate(const AmerFleetTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerFleetTreatyRater::rateCommissionByAge(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.COMMISSIONBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTreatyRater::rateLoadingForTerm(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.LOADINGFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTreatyRater::rateSurcharge(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.SURCHARGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTreatyRater::rateReserveForTerm(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.RESERVEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTreatyRater::rateSurchargeByRoute(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.SURCHARGEBYROUTE", 0.85);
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

double AmerFleetTreatyRater::rateDiscountForTerm(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.DISCOUNTFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTreatyRater::rateSurchargeByAge(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.SURCHARGEBYAGE", 1.25);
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

double AmerFleetTreatyRater::rateLoadingByAge(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.LOADINGBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTreatyRater::rateReserve(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.RESERVE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTreatyRater::rateLevy(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.LEVY", 0.95);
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

double AmerFleetTreatyRater::rateExcessForPeril(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.EXCESSFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTreatyRater::rateDiscountForPeril(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.DISCOUNTFORPERIL", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTreatyRater::rateDiscountByRoute(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.DISCOUNTBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTreatyRater::rateCommissionForTerm(const AmerFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TREATY.COMMISSIONFORTERM", 1.00);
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

}  // namespace qnm::pricing
