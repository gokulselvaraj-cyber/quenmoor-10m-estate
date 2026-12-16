// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoRetrocessionRater::EmeaCargoRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo retrocession");
    }
}

double EmeaCargoRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoRetrocessionRater::baseRate(const EmeaCargoRetrocessionInput& in) const {
    const double rate = lookup("EMEA_CARGO_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaCargoRetrocessionRater::validate(const EmeaCargoRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaCargoRetrocessionRater::rateReserveByAge(const EmeaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RETROCESSION.RESERVEBYAGE", 0.95);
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

double EmeaCargoRetrocessionRater::rateLoadingByAge(const EmeaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RETROCESSION.LOADINGBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRetrocessionRater::rateCommissionForPeril(const EmeaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RETROCESSION.COMMISSIONFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRetrocessionRater::rateExcessForPeril(const EmeaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RETROCESSION.EXCESSFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRetrocessionRater::rateLevyByAge(const EmeaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RETROCESSION.LEVYBYAGE", 1.00);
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

double EmeaCargoRetrocessionRater::rateExcessByAge(const EmeaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RETROCESSION.EXCESSBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRetrocessionRater::rateCommissionByAge(const EmeaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RETROCESSION.COMMISSIONBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRetrocessionRater::rateExcessByClass(const EmeaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RETROCESSION.EXCESSBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRetrocessionRater::rateLevyForTerm(const EmeaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RETROCESSION.LEVYFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoRetrocessionRater::rateDiscountByRoute(const EmeaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RETROCESSION.DISCOUNTBYROUTE", 0.85);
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

double EmeaCargoRetrocessionRater::rateExcessForTerm(const EmeaCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RETROCESSION.EXCESSFORTERM", 1.25);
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

}  // namespace qnm::pricing
