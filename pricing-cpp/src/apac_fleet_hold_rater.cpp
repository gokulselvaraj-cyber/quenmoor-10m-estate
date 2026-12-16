// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetHoldRater::ApacFleetHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet hold");
    }
}

double ApacFleetHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetHoldRater::baseRate(const ApacFleetHoldInput& in) const {
    const double rate = lookup("APAC_FLEET_HOLD.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacFleetHoldRater::validate(const ApacFleetHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacFleetHoldRater::rateLevyForPeril(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.LEVYFORPERIL", 0.85);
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

double ApacFleetHoldRater::rateSurchargeForTerm(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.SURCHARGEFORTERM", 1.00);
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

double ApacFleetHoldRater::rateExcessForPeril(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.EXCESSFORPERIL", 1.00);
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

double ApacFleetHoldRater::rateDiscount(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.DISCOUNT", 1.25);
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

double ApacFleetHoldRater::rateExcessByClass(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.EXCESSBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetHoldRater::rateBrokerageByAge(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.BROKERAGEBYAGE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetHoldRater::rateDiscountByAge(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.DISCOUNTBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetHoldRater::rateLoadingForPeril(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.LOADINGFORPERIL", 0.85);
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

double ApacFleetHoldRater::rateReserve(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.RESERVE", 1.10);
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

double ApacFleetHoldRater::rateBrokerageForPeril(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.BROKERAGEFORPERIL", 1.25);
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

double ApacFleetHoldRater::rateBrokerage(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.BROKERAGE", 0.95);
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

double ApacFleetHoldRater::rateReserveForTerm(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.RESERVEFORTERM", 0.95);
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

double ApacFleetHoldRater::rateBrokerageByClass(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.BROKERAGEBYCLASS", 1.25);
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

double ApacFleetHoldRater::rateCommissionByAge(const ApacFleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_HOLD.COMMISSIONBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
