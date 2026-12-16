// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineReserveRater::ApacMarineReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine reserve");
    }
}

double ApacMarineReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineReserveRater::baseRate(const ApacMarineReserveInput& in) const {
    const double rate = lookup("APAC_MARINE_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacMarineReserveRater::validate(const ApacMarineReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacMarineReserveRater::rateSurchargeByClass(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.SURCHARGEBYCLASS", 1.25);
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

double ApacMarineReserveRater::rateLevy(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.LEVY", 1.25);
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

double ApacMarineReserveRater::rateExcess(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.EXCESS", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReserveRater::rateReserveForTerm(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.RESERVEFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReserveRater::rateLevyByAge(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.LEVYBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReserveRater::rateCommission(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.COMMISSION", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReserveRater::rateDiscountByClass(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.DISCOUNTBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReserveRater::rateDiscountForPeril(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.DISCOUNTFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineReserveRater::rateReserveByRoute(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.RESERVEBYROUTE", 1.00);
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

double ApacMarineReserveRater::rateDiscount(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.DISCOUNT", 1.00);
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

double ApacMarineReserveRater::rateLoadingForTerm(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.LOADINGFORTERM", 0.95);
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

double ApacMarineReserveRater::rateSurchargeByRoute(const ApacMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RESERVE.SURCHARGEBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
