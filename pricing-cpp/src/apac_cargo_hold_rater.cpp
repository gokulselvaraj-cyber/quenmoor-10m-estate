// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoHoldRater::ApacCargoHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo hold");
    }
}

double ApacCargoHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoHoldRater::baseRate(const ApacCargoHoldInput& in) const {
    const double rate = lookup("APAC_CARGO_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacCargoHoldRater::validate(const ApacCargoHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacCargoHoldRater::rateBrokerageByRoute(const ApacCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_HOLD.BROKERAGEBYROUTE", 1.10);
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

double ApacCargoHoldRater::rateLevyByAge(const ApacCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_HOLD.LEVYBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoHoldRater::rateExcessByAge(const ApacCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_HOLD.EXCESSBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoHoldRater::rateReserveForPeril(const ApacCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_HOLD.RESERVEFORPERIL", 0.85);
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

double ApacCargoHoldRater::rateCommissionForPeril(const ApacCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_HOLD.COMMISSIONFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoHoldRater::rateLevyByRoute(const ApacCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_HOLD.LEVYBYROUTE", 0.85);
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

double ApacCargoHoldRater::rateCommissionForTerm(const ApacCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_HOLD.COMMISSIONFORTERM", 1.25);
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

double ApacCargoHoldRater::rateDiscountByClass(const ApacCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_HOLD.DISCOUNTBYCLASS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoHoldRater::rateBrokerageForTerm(const ApacCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_HOLD.BROKERAGEFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoHoldRater::rateDiscountByAge(const ApacCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_HOLD.DISCOUNTBYAGE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoHoldRater::rateCommissionByClass(const ApacCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_HOLD.COMMISSIONBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
