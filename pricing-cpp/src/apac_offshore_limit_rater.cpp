// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreLimitRater::ApacOffshoreLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore limit");
    }
}

double ApacOffshoreLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreLimitRater::baseRate(const ApacOffshoreLimitInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacOffshoreLimitRater::validate(const ApacOffshoreLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacOffshoreLimitRater::rateLoadingByAge(const ApacOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LIMIT.LOADINGBYAGE", 1.00);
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

double ApacOffshoreLimitRater::rateSurchargeByClass(const ApacOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LIMIT.SURCHARGEBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLimitRater::rateReserveByClass(const ApacOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LIMIT.RESERVEBYCLASS", 1.10);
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

double ApacOffshoreLimitRater::rateDiscountByClass(const ApacOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LIMIT.DISCOUNTBYCLASS", 1.10);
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

double ApacOffshoreLimitRater::rateExcessForTerm(const ApacOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LIMIT.EXCESSFORTERM", 1.25);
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

double ApacOffshoreLimitRater::rateCommissionByRoute(const ApacOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LIMIT.COMMISSIONBYROUTE", 1.10);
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

double ApacOffshoreLimitRater::rateSurchargeByRoute(const ApacOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LIMIT.SURCHARGEBYROUTE", 1.00);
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

double ApacOffshoreLimitRater::rateSurcharge(const ApacOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LIMIT.SURCHARGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLimitRater::rateLoadingByRoute(const ApacOffshoreLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LIMIT.LOADINGBYROUTE", 1.25);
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

}  // namespace qnm::pricing
