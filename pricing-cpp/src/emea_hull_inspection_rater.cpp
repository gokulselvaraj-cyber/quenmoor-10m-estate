// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullInspectionRater::EmeaHullInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull inspection");
    }
}

double EmeaHullInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullInspectionRater::baseRate(const EmeaHullInspectionInput& in) const {
    const double rate = lookup("EMEA_HULL_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaHullInspectionRater::validate(const EmeaHullInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaHullInspectionRater::rateExcessByClass(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.EXCESSBYCLASS", 0.95);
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

double EmeaHullInspectionRater::rateSurchargeByRoute(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.SURCHARGEBYROUTE", 0.95);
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

double EmeaHullInspectionRater::rateSurchargeByAge(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.SURCHARGEBYAGE", 1.10);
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

double EmeaHullInspectionRater::rateCommissionForPeril(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.COMMISSIONFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullInspectionRater::rateBrokerage(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.BROKERAGE", 1.00);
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

double EmeaHullInspectionRater::rateExcessForPeril(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.EXCESSFORPERIL", 1.10);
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

double EmeaHullInspectionRater::rateBrokerageByRoute(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.BROKERAGEBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullInspectionRater::rateLoadingByClass(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.LOADINGBYCLASS", 0.95);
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

double EmeaHullInspectionRater::rateCommission(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.COMMISSION", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullInspectionRater::rateLevyByAge(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.LEVYBYAGE", 1.00);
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

double EmeaHullInspectionRater::rateSurchargeForPeril(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.SURCHARGEFORPERIL", 1.25);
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

double EmeaHullInspectionRater::rateDiscount(const EmeaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSPECTION.DISCOUNT", 1.25);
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
