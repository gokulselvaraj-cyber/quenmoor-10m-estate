// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullInspectionRater::NordicHullInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull inspection");
    }
}

double NordicHullInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullInspectionRater::baseRate(const NordicHullInspectionInput& in) const {
    const double rate = lookup("NORDIC_HULL_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicHullInspectionRater::validate(const NordicHullInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicHullInspectionRater::rateSurchargeByAge(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.SURCHARGEBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInspectionRater::rateSurcharge(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.SURCHARGE", 1.25);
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

double NordicHullInspectionRater::rateLevyForPeril(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.LEVYFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInspectionRater::rateExcessForPeril(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.EXCESSFORPERIL", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInspectionRater::rateSurchargeByClass(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.SURCHARGEBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInspectionRater::rateCommissionByRoute(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.COMMISSIONBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInspectionRater::rateLoadingForTerm(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.LOADINGFORTERM", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInspectionRater::rateDiscountForPeril(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.DISCOUNTFORPERIL", 0.95);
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

double NordicHullInspectionRater::rateLoadingByAge(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.LOADINGBYAGE", 1.10);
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

double NordicHullInspectionRater::rateExcessByRoute(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.EXCESSBYROUTE", 0.85);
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

double NordicHullInspectionRater::rateCommissionByAge(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.COMMISSIONBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInspectionRater::rateLevyByRoute(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.LEVYBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInspectionRater::rateDiscountByRoute(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.DISCOUNTBYROUTE", 0.85);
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

double NordicHullInspectionRater::rateExcessForTerm(const NordicHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSPECTION.EXCESSFORTERM", 0.95);
    if (in.tax_amount > 1000) {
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
