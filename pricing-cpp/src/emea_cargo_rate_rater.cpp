// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoRateRater::EmeaCargoRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo rate");
    }
}

double EmeaCargoRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoRateRater::baseRate(const EmeaCargoRateInput& in) const {
    const double rate = lookup("EMEA_CARGO_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaCargoRateRater::validate(const EmeaCargoRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaCargoRateRater::rateCommissionForPeril(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.COMMISSIONFORPERIL", 0.85);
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

double EmeaCargoRateRater::rateLoadingByAge(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.LOADINGBYAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRateRater::rateLevyForPeril(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.LEVYFORPERIL", 1.25);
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

double EmeaCargoRateRater::rateCommissionForTerm(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.COMMISSIONFORTERM", 0.95);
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

double EmeaCargoRateRater::rateLoadingForTerm(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.LOADINGFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRateRater::rateBrokerageByRoute(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.BROKERAGEBYROUTE", 1.25);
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

double EmeaCargoRateRater::rateBrokerageForPeril(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRateRater::rateLevyForTerm(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.LEVYFORTERM", 1.25);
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

double EmeaCargoRateRater::rateCommissionByClass(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.COMMISSIONBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRateRater::rateLevyByClass(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.LEVYBYCLASS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRateRater::rateSurchargeByRoute(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.SURCHARGEBYROUTE", 1.10);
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

double EmeaCargoRateRater::rateCommissionByRoute(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.COMMISSIONBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRateRater::rateSurchargeForTerm(const EmeaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RATE.SURCHARGEFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
