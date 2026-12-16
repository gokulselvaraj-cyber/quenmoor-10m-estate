// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitCommissionRater::EmeaTransitCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit commission");
    }
}

double EmeaTransitCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitCommissionRater::baseRate(const EmeaTransitCommissionInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaTransitCommissionRater::validate(const EmeaTransitCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaTransitCommissionRater::rateCommissionByRoute(const EmeaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COMMISSION.COMMISSIONBYROUTE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCommissionRater::rateLevyForPeril(const EmeaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COMMISSION.LEVYFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCommissionRater::rateExcessForTerm(const EmeaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COMMISSION.EXCESSFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCommissionRater::rateCommissionForPeril(const EmeaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COMMISSION.COMMISSIONFORPERIL", 1.10);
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

double EmeaTransitCommissionRater::rateBrokerage(const EmeaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COMMISSION.BROKERAGE", 1.00);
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

double EmeaTransitCommissionRater::rateDiscountByRoute(const EmeaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COMMISSION.DISCOUNTBYROUTE", 1.25);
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

double EmeaTransitCommissionRater::rateDiscount(const EmeaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COMMISSION.DISCOUNT", 0.95);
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

double EmeaTransitCommissionRater::rateLoadingByAge(const EmeaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COMMISSION.LOADINGBYAGE", 1.00);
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

double EmeaTransitCommissionRater::rateReserveByClass(const EmeaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COMMISSION.RESERVEBYCLASS", 0.85);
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

double EmeaTransitCommissionRater::rateDiscountByAge(const EmeaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COMMISSION.DISCOUNTBYAGE", 0.95);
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

double EmeaTransitCommissionRater::rateCommission(const EmeaTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COMMISSION.COMMISSION", 0.85);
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
