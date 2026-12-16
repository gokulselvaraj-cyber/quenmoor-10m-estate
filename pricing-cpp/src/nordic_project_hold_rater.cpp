// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectHoldRater::NordicProjectHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project hold");
    }
}

double NordicProjectHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectHoldRater::baseRate(const NordicProjectHoldInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_HOLD.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicProjectHoldRater::validate(const NordicProjectHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicProjectHoldRater::rateReserve(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.RESERVE", 1.25);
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

double NordicProjectHoldRater::rateExcessForPeril(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.EXCESSFORPERIL", 0.95);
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

double NordicProjectHoldRater::rateReserveForTerm(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.RESERVEFORTERM", 0.85);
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

double NordicProjectHoldRater::rateSurchargeForTerm(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.SURCHARGEFORTERM", 1.25);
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

double NordicProjectHoldRater::rateCommissionByAge(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.COMMISSIONBYAGE", 1.00);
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

double NordicProjectHoldRater::rateBrokerageByClass(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectHoldRater::rateCommissionForPeril(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.COMMISSIONFORPERIL", 1.00);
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

double NordicProjectHoldRater::rateExcessByAge(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.EXCESSBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectHoldRater::rateSurchargeByClass(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.SURCHARGEBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectHoldRater::rateBrokerageForTerm(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.BROKERAGEFORTERM", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectHoldRater::rateBrokerageForPeril(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.BROKERAGEFORPERIL", 1.00);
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

double NordicProjectHoldRater::rateSurchargeForPeril(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.SURCHARGEFORPERIL", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectHoldRater::rateSurcharge(const NordicProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_HOLD.SURCHARGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
