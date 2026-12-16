// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineInstalmentRater::AmerMarineInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine instalment");
    }
}

double AmerMarineInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineInstalmentRater::baseRate(const AmerMarineInstalmentInput& in) const {
    const double rate = lookup("AMER_MARINE_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerMarineInstalmentRater::validate(const AmerMarineInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerMarineInstalmentRater::rateLoadingByClass(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.LOADINGBYCLASS", 0.85);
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

double AmerMarineInstalmentRater::rateBrokerageByClass(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.BROKERAGEBYCLASS", 1.10);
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

double AmerMarineInstalmentRater::rateExcessForPeril(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.EXCESSFORPERIL", 0.95);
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

double AmerMarineInstalmentRater::rateCommission(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.COMMISSION", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineInstalmentRater::rateLoadingForPeril(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.LOADINGFORPERIL", 0.85);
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

double AmerMarineInstalmentRater::rateDiscountByRoute(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.DISCOUNTBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineInstalmentRater::rateDiscount(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.DISCOUNT", 0.95);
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

double AmerMarineInstalmentRater::rateReserveByRoute(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.RESERVEBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineInstalmentRater::rateSurchargeByClass(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.SURCHARGEBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineInstalmentRater::rateReserveForPeril(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.RESERVEFORPERIL", 0.85);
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

double AmerMarineInstalmentRater::rateLevyByClass(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.LEVYBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineInstalmentRater::rateReserveForTerm(const AmerMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INSTALMENT.RESERVEFORTERM", 1.00);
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

}  // namespace qnm::pricing
