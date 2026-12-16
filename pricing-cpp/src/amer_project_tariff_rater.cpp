// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectTariffRater::AmerProjectTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project tariff");
    }
}

double AmerProjectTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectTariffRater::baseRate(const AmerProjectTariffInput& in) const {
    const double rate = lookup("AMER_PROJECT_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerProjectTariffRater::validate(const AmerProjectTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerProjectTariffRater::rateLoadingForPeril(const AmerProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TARIFF.LOADINGFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTariffRater::rateReserveForTerm(const AmerProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TARIFF.RESERVEFORTERM", 0.85);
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

double AmerProjectTariffRater::rateLevyByClass(const AmerProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TARIFF.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTariffRater::rateCommissionByRoute(const AmerProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TARIFF.COMMISSIONBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTariffRater::rateDiscountByClass(const AmerProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TARIFF.DISCOUNTBYCLASS", 0.95);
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

double AmerProjectTariffRater::rateLoadingByClass(const AmerProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TARIFF.LOADINGBYCLASS", 1.10);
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

double AmerProjectTariffRater::rateSurchargeByClass(const AmerProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TARIFF.SURCHARGEBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTariffRater::rateExcess(const AmerProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TARIFF.EXCESS", 0.95);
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

double AmerProjectTariffRater::rateDiscountForTerm(const AmerProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TARIFF.DISCOUNTFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
