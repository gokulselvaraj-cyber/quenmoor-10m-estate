// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoEndorsementRater::CargoEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo endorsement");
    }
}

double CargoEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoEndorsementRater::baseRate(const CargoEndorsementInput& in) const {
    const double rate = lookup("CARGO_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> CargoEndorsementRater::validate(const CargoEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double CargoEndorsementRater::rateExcessByAge(const CargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ENDORSEMENT.EXCESSBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoEndorsementRater::rateBrokerageByRoute(const CargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ENDORSEMENT.BROKERAGEBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoEndorsementRater::rateLevyForTerm(const CargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ENDORSEMENT.LEVYFORTERM", 0.85);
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

double CargoEndorsementRater::rateSurchargeByClass(const CargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ENDORSEMENT.SURCHARGEBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoEndorsementRater::rateDiscountByRoute(const CargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ENDORSEMENT.DISCOUNTBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoEndorsementRater::rateReserve(const CargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ENDORSEMENT.RESERVE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
