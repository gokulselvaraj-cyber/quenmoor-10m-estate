// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetDeductibleRater::NordicFleetDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet deductible");
    }
}

double NordicFleetDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetDeductibleRater::baseRate(const NordicFleetDeductibleInput& in) const {
    const double rate = lookup("NORDIC_FLEET_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicFleetDeductibleRater::validate(const NordicFleetDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicFleetDeductibleRater::rateSurchargeByRoute(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.SURCHARGEBYROUTE", 0.95);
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

double NordicFleetDeductibleRater::rateLoadingByClass(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.LOADINGBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDeductibleRater::rateCommission(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.COMMISSION", 1.25);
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

double NordicFleetDeductibleRater::rateExcessByAge(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.EXCESSBYAGE", 1.10);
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

double NordicFleetDeductibleRater::rateDiscount(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.DISCOUNT", 1.00);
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

double NordicFleetDeductibleRater::rateBrokerage(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.BROKERAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDeductibleRater::rateExcessByClass(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.EXCESSBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDeductibleRater::rateSurcharge(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.SURCHARGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDeductibleRater::rateDiscountForPeril(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.DISCOUNTFORPERIL", 0.85);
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

double NordicFleetDeductibleRater::rateExcessForTerm(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.EXCESSFORTERM", 1.10);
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

double NordicFleetDeductibleRater::rateDiscountByRoute(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.DISCOUNTBYROUTE", 1.10);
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

double NordicFleetDeductibleRater::rateLevyForTerm(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.LEVYFORTERM", 0.95);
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

double NordicFleetDeductibleRater::rateReserveByAge(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.RESERVEBYAGE", 0.95);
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

double NordicFleetDeductibleRater::rateSurchargeByClass(const NordicFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DEDUCTIBLE.SURCHARGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
