// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullVoyageRater::HullVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull voyage");
    }
}

double HullVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullVoyageRater::baseRate(const HullVoyageInput& in) const {
    const double rate = lookup("HULL_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> HullVoyageRater::validate(const HullVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double HullVoyageRater::rateCommissionByAge(const HullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_VOYAGE.COMMISSIONBYAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullVoyageRater::rateLoadingForTerm(const HullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_VOYAGE.LOADINGFORTERM", 0.85);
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

double HullVoyageRater::rateBrokerageByRoute(const HullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_VOYAGE.BROKERAGEBYROUTE", 1.10);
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

double HullVoyageRater::rateCommissionByClass(const HullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_VOYAGE.COMMISSIONBYCLASS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullVoyageRater::rateLevy(const HullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_VOYAGE.LEVY", 1.00);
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

double HullVoyageRater::rateLevyForPeril(const HullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_VOYAGE.LEVYFORPERIL", 1.10);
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

double HullVoyageRater::rateCommissionForTerm(const HullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_VOYAGE.COMMISSIONFORTERM", 1.00);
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

double HullVoyageRater::rateReserveForTerm(const HullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_VOYAGE.RESERVEFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullVoyageRater::rateLoadingByRoute(const HullVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_VOYAGE.LOADINGBYROUTE", 0.85);
    if (in.net_amount > 50000) {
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
