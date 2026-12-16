// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandInspectionRater::AmerInlandInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland inspection");
    }
}

double AmerInlandInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandInspectionRater::baseRate(const AmerInlandInspectionInput& in) const {
    const double rate = lookup("AMER_INLAND_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerInlandInspectionRater::validate(const AmerInlandInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerInlandInspectionRater::rateDiscountByClass(const AmerInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSPECTION.DISCOUNTBYCLASS", 1.00);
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

double AmerInlandInspectionRater::rateCommissionByAge(const AmerInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSPECTION.COMMISSIONBYAGE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandInspectionRater::rateCommissionForPeril(const AmerInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSPECTION.COMMISSIONFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandInspectionRater::rateReserveForPeril(const AmerInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSPECTION.RESERVEFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandInspectionRater::rateLevyByRoute(const AmerInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSPECTION.LEVYBYROUTE", 0.95);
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

double AmerInlandInspectionRater::rateDiscount(const AmerInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSPECTION.DISCOUNT", 1.25);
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

double AmerInlandInspectionRater::rateLoadingByAge(const AmerInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSPECTION.LOADINGBYAGE", 1.25);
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

double AmerInlandInspectionRater::rateLoadingForTerm(const AmerInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSPECTION.LOADINGFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandInspectionRater::rateCommissionByClass(const AmerInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSPECTION.COMMISSIONBYCLASS", 1.25);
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

double AmerInlandInspectionRater::rateBrokerage(const AmerInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSPECTION.BROKERAGE", 1.00);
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

}  // namespace qnm::pricing
