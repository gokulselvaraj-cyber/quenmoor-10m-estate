// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreTariffRater::AmerOffshoreTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore tariff");
    }
}

double AmerOffshoreTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreTariffRater::baseRate(const AmerOffshoreTariffInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerOffshoreTariffRater::validate(const AmerOffshoreTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerOffshoreTariffRater::rateBrokerageByRoute(const AmerOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TARIFF.BROKERAGEBYROUTE", 1.25);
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

double AmerOffshoreTariffRater::rateExcess(const AmerOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TARIFF.EXCESS", 1.00);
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

double AmerOffshoreTariffRater::rateLoadingByRoute(const AmerOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TARIFF.LOADINGBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreTariffRater::rateBrokerageForPeril(const AmerOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TARIFF.BROKERAGEFORPERIL", 0.85);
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

double AmerOffshoreTariffRater::rateLevy(const AmerOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TARIFF.LEVY", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreTariffRater::rateReserveForTerm(const AmerOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TARIFF.RESERVEFORTERM", 0.95);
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

double AmerOffshoreTariffRater::rateDiscountForPeril(const AmerOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TARIFF.DISCOUNTFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreTariffRater::rateCommissionByRoute(const AmerOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TARIFF.COMMISSIONBYROUTE", 0.85);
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

double AmerOffshoreTariffRater::rateCommissionByClass(const AmerOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TARIFF.COMMISSIONBYCLASS", 0.85);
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

double AmerOffshoreTariffRater::rateLoadingByClass(const AmerOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TARIFF.LOADINGBYCLASS", 1.00);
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

double AmerOffshoreTariffRater::rateSurchargeForPeril(const AmerOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TARIFF.SURCHARGEFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
