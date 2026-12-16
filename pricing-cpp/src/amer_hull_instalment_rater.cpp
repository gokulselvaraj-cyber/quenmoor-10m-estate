// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullInstalmentRater::AmerHullInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull instalment");
    }
}

double AmerHullInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullInstalmentRater::baseRate(const AmerHullInstalmentInput& in) const {
    const double rate = lookup("AMER_HULL_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerHullInstalmentRater::validate(const AmerHullInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerHullInstalmentRater::rateLoading(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.LOADING", 0.85);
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

double AmerHullInstalmentRater::rateExcessByAge(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.EXCESSBYAGE", 1.25);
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

double AmerHullInstalmentRater::rateCommissionByAge(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.COMMISSIONBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInstalmentRater::rateReserve(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.RESERVE", 1.00);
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

double AmerHullInstalmentRater::rateLevyByClass(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.LEVYBYCLASS", 0.85);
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

double AmerHullInstalmentRater::rateLevyByAge(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.LEVYBYAGE", 1.25);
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

double AmerHullInstalmentRater::rateExcessForPeril(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.EXCESSFORPERIL", 1.10);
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

double AmerHullInstalmentRater::rateExcessByClass(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.EXCESSBYCLASS", 0.85);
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

double AmerHullInstalmentRater::rateBrokerageForPeril(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.BROKERAGEFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInstalmentRater::rateLoadingByRoute(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.LOADINGBYROUTE", 0.95);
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

double AmerHullInstalmentRater::rateLevyByRoute(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.LEVYBYROUTE", 1.25);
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

double AmerHullInstalmentRater::rateCommissionForPeril(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.COMMISSIONFORPERIL", 0.85);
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

double AmerHullInstalmentRater::rateSurchargeByClass(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.SURCHARGEBYCLASS", 1.10);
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

double AmerHullInstalmentRater::rateLoadingByAge(const AmerHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSTALMENT.LOADINGBYAGE", 0.95);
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
