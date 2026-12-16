// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreRetrocessionRater::AmerOffshoreRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore retrocession");
    }
}

double AmerOffshoreRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreRetrocessionRater::baseRate(const AmerOffshoreRetrocessionInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerOffshoreRetrocessionRater::validate(const AmerOffshoreRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerOffshoreRetrocessionRater::rateLoading(const AmerOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RETROCESSION.LOADING", 1.00);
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

double AmerOffshoreRetrocessionRater::rateDiscountByRoute(const AmerOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RETROCESSION.DISCOUNTBYROUTE", 1.00);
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

double AmerOffshoreRetrocessionRater::rateReserveByRoute(const AmerOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RETROCESSION.RESERVEBYROUTE", 1.25);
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

double AmerOffshoreRetrocessionRater::rateExcessForPeril(const AmerOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RETROCESSION.EXCESSFORPERIL", 1.10);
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

double AmerOffshoreRetrocessionRater::rateBrokerageForTerm(const AmerOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RETROCESSION.BROKERAGEFORTERM", 1.00);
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

double AmerOffshoreRetrocessionRater::rateSurchargeByClass(const AmerOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RETROCESSION.SURCHARGEBYCLASS", 0.85);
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

double AmerOffshoreRetrocessionRater::rateCommissionForTerm(const AmerOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RETROCESSION.COMMISSIONFORTERM", 0.95);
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

double AmerOffshoreRetrocessionRater::rateReserveByClass(const AmerOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RETROCESSION.RESERVEBYCLASS", 0.95);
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
