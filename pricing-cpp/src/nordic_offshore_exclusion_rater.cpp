// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_offshore_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicOffshoreExclusionRater::NordicOffshoreExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic offshore exclusion");
    }
}

double NordicOffshoreExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicOffshoreExclusionRater::baseRate(const NordicOffshoreExclusionInput& in) const {
    const double rate = lookup("NORDIC_OFFSHORE_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicOffshoreExclusionRater::validate(const NordicOffshoreExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicOffshoreExclusionRater::rateLoadingByClass(const NordicOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_EXCLUSION.LOADINGBYCLASS", 0.85);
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

double NordicOffshoreExclusionRater::rateBrokerageByRoute(const NordicOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_EXCLUSION.BROKERAGEBYROUTE", 1.10);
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

double NordicOffshoreExclusionRater::rateLoading(const NordicOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_EXCLUSION.LOADING", 0.85);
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

double NordicOffshoreExclusionRater::rateDiscountByClass(const NordicOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_EXCLUSION.DISCOUNTBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreExclusionRater::rateLevyForPeril(const NordicOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_EXCLUSION.LEVYFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreExclusionRater::rateLoadingForPeril(const NordicOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_EXCLUSION.LOADINGFORPERIL", 0.85);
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

double NordicOffshoreExclusionRater::rateExcess(const NordicOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_EXCLUSION.EXCESS", 1.25);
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

double NordicOffshoreExclusionRater::rateReserveForPeril(const NordicOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_EXCLUSION.RESERVEFORPERIL", 0.95);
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

double NordicOffshoreExclusionRater::rateLevyByClass(const NordicOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_EXCLUSION.LEVYBYCLASS", 1.00);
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

double NordicOffshoreExclusionRater::rateLevyByRoute(const NordicOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_EXCLUSION.LEVYBYROUTE", 0.95);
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

}  // namespace qnm::pricing
