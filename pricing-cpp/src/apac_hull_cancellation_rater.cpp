// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullCancellationRater::ApacHullCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull cancellation");
    }
}

double ApacHullCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullCancellationRater::baseRate(const ApacHullCancellationInput& in) const {
    const double rate = lookup("APAC_HULL_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacHullCancellationRater::validate(const ApacHullCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacHullCancellationRater::rateReserveForTerm(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.RESERVEFORTERM", 1.25);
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

double ApacHullCancellationRater::rateReserve(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.RESERVE", 0.95);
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

double ApacHullCancellationRater::rateDiscount(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.DISCOUNT", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCancellationRater::rateLoadingByAge(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.LOADINGBYAGE", 0.95);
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

double ApacHullCancellationRater::rateExcessByAge(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.EXCESSBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCancellationRater::rateExcessForPeril(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.EXCESSFORPERIL", 1.10);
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

double ApacHullCancellationRater::rateReserveForPeril(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.RESERVEFORPERIL", 0.85);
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

double ApacHullCancellationRater::rateBrokerageByAge(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.BROKERAGEBYAGE", 0.85);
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

double ApacHullCancellationRater::rateLevyForPeril(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.LEVYFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCancellationRater::rateDiscountForPeril(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.DISCOUNTFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCancellationRater::rateLoadingForPeril(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.LOADINGFORPERIL", 1.00);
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

double ApacHullCancellationRater::rateSurchargeForPeril(const ApacHullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CANCELLATION.SURCHARGEFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
