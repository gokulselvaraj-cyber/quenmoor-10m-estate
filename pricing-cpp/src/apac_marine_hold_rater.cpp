// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineHoldRater::ApacMarineHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine hold");
    }
}

double ApacMarineHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineHoldRater::baseRate(const ApacMarineHoldInput& in) const {
    const double rate = lookup("APAC_MARINE_HOLD.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacMarineHoldRater::validate(const ApacMarineHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacMarineHoldRater::rateReserveByRoute(const ApacMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_HOLD.RESERVEBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineHoldRater::rateLoadingForTerm(const ApacMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_HOLD.LOADINGFORTERM", 1.00);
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

double ApacMarineHoldRater::rateLevy(const ApacMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_HOLD.LEVY", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineHoldRater::rateBrokerageByRoute(const ApacMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_HOLD.BROKERAGEBYROUTE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineHoldRater::rateExcessByAge(const ApacMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_HOLD.EXCESSBYAGE", 1.00);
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

double ApacMarineHoldRater::rateSurchargeByClass(const ApacMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_HOLD.SURCHARGEBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineHoldRater::rateLevyForPeril(const ApacMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_HOLD.LEVYFORPERIL", 0.95);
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

double ApacMarineHoldRater::rateSurcharge(const ApacMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_HOLD.SURCHARGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineHoldRater::rateDiscountByClass(const ApacMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_HOLD.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
