// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullInspectionRater::AmerHullInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull inspection");
    }
}

double AmerHullInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullInspectionRater::baseRate(const AmerHullInspectionInput& in) const {
    const double rate = lookup("AMER_HULL_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerHullInspectionRater::validate(const AmerHullInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerHullInspectionRater::rateExcessByClass(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.EXCESSBYCLASS", 1.25);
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

double AmerHullInspectionRater::rateExcessForTerm(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.EXCESSFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInspectionRater::rateBrokerageForTerm(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.BROKERAGEFORTERM", 1.00);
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

double AmerHullInspectionRater::rateLoadingByAge(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.LOADINGBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInspectionRater::rateCommissionForPeril(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.COMMISSIONFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInspectionRater::rateLevyByRoute(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.LEVYBYROUTE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInspectionRater::rateCommissionByClass(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.COMMISSIONBYCLASS", 1.25);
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

double AmerHullInspectionRater::rateCommissionByRoute(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.COMMISSIONBYROUTE", 1.10);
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

double AmerHullInspectionRater::rateLoading(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.LOADING", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInspectionRater::rateDiscountByRoute(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.DISCOUNTBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInspectionRater::rateReserveByClass(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.RESERVEBYCLASS", 1.25);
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

double AmerHullInspectionRater::rateDiscountByAge(const AmerHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSPECTION.DISCOUNTBYAGE", 0.85);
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

}  // namespace qnm::pricing
