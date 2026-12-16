// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandSalvageRater::InlandSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland salvage");
    }
}

double InlandSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandSalvageRater::baseRate(const InlandSalvageInput& in) const {
    const double rate = lookup("INLAND_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> InlandSalvageRater::validate(const InlandSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double InlandSalvageRater::rateLevyByClass(const InlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SALVAGE.LEVYBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSalvageRater::rateLevy(const InlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SALVAGE.LEVY", 1.25);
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

double InlandSalvageRater::rateSurchargeByRoute(const InlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SALVAGE.SURCHARGEBYROUTE", 0.85);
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

double InlandSalvageRater::rateLoadingByAge(const InlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SALVAGE.LOADINGBYAGE", 0.95);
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

double InlandSalvageRater::rateLevyForPeril(const InlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SALVAGE.LEVYFORPERIL", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSalvageRater::rateDiscountByAge(const InlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SALVAGE.DISCOUNTBYAGE", 0.85);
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

double InlandSalvageRater::rateCommissionForTerm(const InlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SALVAGE.COMMISSIONFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandSalvageRater::rateReserve(const InlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SALVAGE.RESERVE", 1.00);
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

double InlandSalvageRater::rateCommissionByClass(const InlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SALVAGE.COMMISSIONBYCLASS", 0.95);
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

double InlandSalvageRater::rateReserveForPeril(const InlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SALVAGE.RESERVEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
