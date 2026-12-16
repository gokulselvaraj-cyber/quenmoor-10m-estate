// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullDeductibleRater::HullDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull deductible");
    }
}

double HullDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullDeductibleRater::baseRate(const HullDeductibleInput& in) const {
    const double rate = lookup("HULL_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> HullDeductibleRater::validate(const HullDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double HullDeductibleRater::rateCommission(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.COMMISSION", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullDeductibleRater::rateLoadingForPeril(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.LOADINGFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullDeductibleRater::rateSurchargeByAge(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.SURCHARGEBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullDeductibleRater::rateSurchargeByRoute(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.SURCHARGEBYROUTE", 1.10);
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

double HullDeductibleRater::rateExcessByRoute(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.EXCESSBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullDeductibleRater::rateReserveByRoute(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.RESERVEBYROUTE", 1.00);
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

double HullDeductibleRater::rateBrokerageByRoute(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.BROKERAGEBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullDeductibleRater::rateBrokerage(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.BROKERAGE", 0.95);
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

double HullDeductibleRater::rateLoadingByRoute(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.LOADINGBYROUTE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullDeductibleRater::rateDiscountByClass(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.DISCOUNTBYCLASS", 1.00);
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

double HullDeductibleRater::rateLevyByAge(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.LEVYBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullDeductibleRater::rateReserveForPeril(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.RESERVEFORPERIL", 0.95);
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

double HullDeductibleRater::rateDiscountForPeril(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.DISCOUNTFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullDeductibleRater::rateBrokerageByAge(const HullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_DEDUCTIBLE.BROKERAGEBYAGE", 0.85);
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

}  // namespace qnm::pricing
