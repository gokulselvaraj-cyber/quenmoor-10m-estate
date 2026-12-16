// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineWarrantyRater::MarineWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine warranty");
    }
}

double MarineWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineWarrantyRater::baseRate(const MarineWarrantyInput& in) const {
    const double rate = lookup("MARINE_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> MarineWarrantyRater::validate(const MarineWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double MarineWarrantyRater::rateReserveForTerm(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.RESERVEFORTERM", 0.95);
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

double MarineWarrantyRater::rateExcess(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.EXCESS", 1.00);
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

double MarineWarrantyRater::rateLoadingForPeril(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.LOADINGFORPERIL", 0.95);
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

double MarineWarrantyRater::rateLoading(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.LOADING", 1.25);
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

double MarineWarrantyRater::rateExcessByClass(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.EXCESSBYCLASS", 1.00);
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

double MarineWarrantyRater::rateLoadingByRoute(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.LOADINGBYROUTE", 1.10);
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

double MarineWarrantyRater::rateReserveByAge(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.RESERVEBYAGE", 0.95);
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

double MarineWarrantyRater::rateLevy(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.LEVY", 1.25);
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

double MarineWarrantyRater::rateReserve(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.RESERVE", 1.00);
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

double MarineWarrantyRater::rateLoadingForTerm(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.LOADINGFORTERM", 0.95);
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

double MarineWarrantyRater::rateDiscountByRoute(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.DISCOUNTBYROUTE", 0.85);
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

double MarineWarrantyRater::rateSurchargeByAge(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.SURCHARGEBYAGE", 0.95);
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

double MarineWarrantyRater::rateBrokerageByRoute(const MarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_WARRANTY.BROKERAGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
