// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoCarrierRater::EmeaCargoCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo carrier");
    }
}

double EmeaCargoCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoCarrierRater::baseRate(const EmeaCargoCarrierInput& in) const {
    const double rate = lookup("EMEA_CARGO_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaCargoCarrierRater::validate(const EmeaCargoCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaCargoCarrierRater::rateSurchargeByAge(const EmeaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CARRIER.SURCHARGEBYAGE", 1.10);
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

double EmeaCargoCarrierRater::rateLoadingForPeril(const EmeaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CARRIER.LOADINGFORPERIL", 1.25);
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

double EmeaCargoCarrierRater::rateBrokerageByAge(const EmeaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CARRIER.BROKERAGEBYAGE", 0.95);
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

double EmeaCargoCarrierRater::rateExcessForTerm(const EmeaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CARRIER.EXCESSFORTERM", 1.25);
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

double EmeaCargoCarrierRater::rateReserve(const EmeaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CARRIER.RESERVE", 1.00);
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

double EmeaCargoCarrierRater::rateLoadingForTerm(const EmeaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CARRIER.LOADINGFORTERM", 1.25);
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

double EmeaCargoCarrierRater::rateDiscountForTerm(const EmeaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CARRIER.DISCOUNTFORTERM", 1.10);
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

double EmeaCargoCarrierRater::rateBrokerageForPeril(const EmeaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CARRIER.BROKERAGEFORPERIL", 0.95);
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

double EmeaCargoCarrierRater::rateLoadingByClass(const EmeaCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CARRIER.LOADINGBYCLASS", 1.25);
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

}  // namespace qnm::pricing
