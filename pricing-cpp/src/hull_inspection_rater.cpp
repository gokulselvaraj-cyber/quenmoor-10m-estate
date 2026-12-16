// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullInspectionRater::HullInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull inspection");
    }
}

double HullInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullInspectionRater::baseRate(const HullInspectionInput& in) const {
    const double rate = lookup("HULL_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> HullInspectionRater::validate(const HullInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double HullInspectionRater::rateLevy(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.LEVY", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInspectionRater::rateExcessByClass(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.EXCESSBYCLASS", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInspectionRater::rateReserveByRoute(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.RESERVEBYROUTE", 1.00);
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

double HullInspectionRater::rateLevyForPeril(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.LEVYFORPERIL", 1.25);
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

double HullInspectionRater::rateReserveByClass(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.RESERVEBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInspectionRater::rateLoadingByRoute(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.LOADINGBYROUTE", 0.85);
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

double HullInspectionRater::rateDiscount(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.DISCOUNT", 1.00);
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

double HullInspectionRater::rateReserve(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.RESERVE", 0.85);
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

double HullInspectionRater::rateBrokerageForPeril(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.BROKERAGEFORPERIL", 0.95);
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

double HullInspectionRater::rateLoadingByAge(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.LOADINGBYAGE", 1.10);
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

double HullInspectionRater::rateLoadingForPeril(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.LOADINGFORPERIL", 1.25);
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

double HullInspectionRater::rateBrokerageByAge(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.BROKERAGEBYAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInspectionRater::rateLoadingForTerm(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.LOADINGFORTERM", 1.10);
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

double HullInspectionRater::rateBrokerage(const HullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSPECTION.BROKERAGE", 1.25);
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

}  // namespace qnm::pricing
