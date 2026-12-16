// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectSlipRater::NordicProjectSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project slip");
    }
}

double NordicProjectSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectSlipRater::baseRate(const NordicProjectSlipInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicProjectSlipRater::validate(const NordicProjectSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicProjectSlipRater::rateLevyForPeril(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.LEVYFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSlipRater::rateCommissionByClass(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.COMMISSIONBYCLASS", 0.85);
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

double NordicProjectSlipRater::rateSurchargeByClass(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.SURCHARGEBYCLASS", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSlipRater::rateLevyForTerm(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.LEVYFORTERM", 1.10);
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

double NordicProjectSlipRater::rateExcessByAge(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.EXCESSBYAGE", 0.85);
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

double NordicProjectSlipRater::rateExcessByClass(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.EXCESSBYCLASS", 0.85);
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

double NordicProjectSlipRater::rateDiscountByAge(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.DISCOUNTBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSlipRater::rateReserveByClass(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.RESERVEBYCLASS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSlipRater::rateBrokerageByAge(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.BROKERAGEBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSlipRater::rateBrokerage(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.BROKERAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSlipRater::rateLoadingByClass(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.LOADINGBYCLASS", 1.10);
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

double NordicProjectSlipRater::rateBrokerageByClass(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.BROKERAGEBYCLASS", 1.00);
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

double NordicProjectSlipRater::rateReserveByAge(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.RESERVEBYAGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSlipRater::rateExcess(const NordicProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SLIP.EXCESS", 1.10);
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

}  // namespace qnm::pricing
