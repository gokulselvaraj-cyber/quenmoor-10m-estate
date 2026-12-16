// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoWarrantyRater::NordicCargoWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo warranty");
    }
}

double NordicCargoWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoWarrantyRater::baseRate(const NordicCargoWarrantyInput& in) const {
    const double rate = lookup("NORDIC_CARGO_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicCargoWarrantyRater::validate(const NordicCargoWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double NordicCargoWarrantyRater::rateExcessForTerm(const NordicCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_WARRANTY.EXCESSFORTERM", 1.25);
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

double NordicCargoWarrantyRater::rateExcessForPeril(const NordicCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_WARRANTY.EXCESSFORPERIL", 1.00);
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

double NordicCargoWarrantyRater::rateLoadingByRoute(const NordicCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_WARRANTY.LOADINGBYROUTE", 0.95);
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

double NordicCargoWarrantyRater::rateSurchargeByRoute(const NordicCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_WARRANTY.SURCHARGEBYROUTE", 1.25);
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

double NordicCargoWarrantyRater::rateDiscountByAge(const NordicCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_WARRANTY.DISCOUNTBYAGE", 1.25);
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

double NordicCargoWarrantyRater::rateReserveByClass(const NordicCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_WARRANTY.RESERVEBYCLASS", 1.25);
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

double NordicCargoWarrantyRater::rateCommissionByClass(const NordicCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_WARRANTY.COMMISSIONBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoWarrantyRater::rateCommissionForTerm(const NordicCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_WARRANTY.COMMISSIONFORTERM", 1.10);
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

double NordicCargoWarrantyRater::rateExcess(const NordicCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_WARRANTY.EXCESS", 0.95);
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

double NordicCargoWarrantyRater::rateSurchargeForTerm(const NordicCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_WARRANTY.SURCHARGEFORTERM", 1.00);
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

double NordicCargoWarrantyRater::rateDiscountForPeril(const NordicCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_WARRANTY.DISCOUNTFORPERIL", 0.85);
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

}  // namespace qnm::pricing
