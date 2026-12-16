// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullInspectionRater::ApacHullInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull inspection");
    }
}

double ApacHullInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullInspectionRater::baseRate(const ApacHullInspectionInput& in) const {
    const double rate = lookup("APAC_HULL_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacHullInspectionRater::validate(const ApacHullInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacHullInspectionRater::rateLevyByAge(const ApacHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSPECTION.LEVYBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInspectionRater::rateReserveForPeril(const ApacHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSPECTION.RESERVEFORPERIL", 1.25);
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

double ApacHullInspectionRater::rateExcessByAge(const ApacHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSPECTION.EXCESSBYAGE", 0.95);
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

double ApacHullInspectionRater::rateBrokerage(const ApacHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSPECTION.BROKERAGE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInspectionRater::rateExcess(const ApacHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSPECTION.EXCESS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInspectionRater::rateDiscount(const ApacHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSPECTION.DISCOUNT", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInspectionRater::rateSurcharge(const ApacHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSPECTION.SURCHARGE", 0.85);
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

double ApacHullInspectionRater::rateDiscountByAge(const ApacHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSPECTION.DISCOUNTBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInspectionRater::rateLoading(const ApacHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSPECTION.LOADING", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInspectionRater::rateExcessForPeril(const ApacHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSPECTION.EXCESSFORPERIL", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullInspectionRater::rateLevy(const ApacHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_INSPECTION.LEVY", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
