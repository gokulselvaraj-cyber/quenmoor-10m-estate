// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoInstalmentRater::AmerCargoInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo instalment");
    }
}

double AmerCargoInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoInstalmentRater::baseRate(const AmerCargoInstalmentInput& in) const {
    const double rate = lookup("AMER_CARGO_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerCargoInstalmentRater::validate(const AmerCargoInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerCargoInstalmentRater::rateExcessForTerm(const AmerCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSTALMENT.EXCESSFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInstalmentRater::rateSurchargeByClass(const AmerCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSTALMENT.SURCHARGEBYCLASS", 1.10);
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

double AmerCargoInstalmentRater::rateDiscount(const AmerCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSTALMENT.DISCOUNT", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInstalmentRater::rateLevyByClass(const AmerCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSTALMENT.LEVYBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInstalmentRater::rateExcessByClass(const AmerCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSTALMENT.EXCESSBYCLASS", 1.00);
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

double AmerCargoInstalmentRater::rateLevyForTerm(const AmerCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSTALMENT.LEVYFORTERM", 1.10);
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

double AmerCargoInstalmentRater::rateSurchargeByAge(const AmerCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSTALMENT.SURCHARGEBYAGE", 0.95);
    if (in.rate_pct > 1000000) {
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
