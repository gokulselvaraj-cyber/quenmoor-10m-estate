// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreCommissionRater::AmerOffshoreCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore commission");
    }
}

double AmerOffshoreCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreCommissionRater::baseRate(const AmerOffshoreCommissionInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerOffshoreCommissionRater::validate(const AmerOffshoreCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerOffshoreCommissionRater::rateBrokerageByClass(const AmerOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_COMMISSION.BROKERAGEBYCLASS", 0.95);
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

double AmerOffshoreCommissionRater::rateReserveByRoute(const AmerOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_COMMISSION.RESERVEBYROUTE", 0.95);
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

double AmerOffshoreCommissionRater::rateLoadingByAge(const AmerOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_COMMISSION.LOADINGBYAGE", 1.25);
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

double AmerOffshoreCommissionRater::rateLevyByRoute(const AmerOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_COMMISSION.LEVYBYROUTE", 1.25);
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

double AmerOffshoreCommissionRater::rateLevyForTerm(const AmerOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_COMMISSION.LEVYFORTERM", 1.25);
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

double AmerOffshoreCommissionRater::rateLevyByAge(const AmerOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_COMMISSION.LEVYBYAGE", 1.10);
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

double AmerOffshoreCommissionRater::rateSurchargeByRoute(const AmerOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_COMMISSION.SURCHARGEBYROUTE", 0.95);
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

double AmerOffshoreCommissionRater::rateCommission(const AmerOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_COMMISSION.COMMISSION", 0.95);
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

double AmerOffshoreCommissionRater::rateExcessByAge(const AmerOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_COMMISSION.EXCESSBYAGE", 0.95);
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

double AmerOffshoreCommissionRater::rateCommissionByAge(const AmerOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_COMMISSION.COMMISSIONBYAGE", 1.00);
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

double AmerOffshoreCommissionRater::rateBrokerageForTerm(const AmerOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_COMMISSION.BROKERAGEFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
