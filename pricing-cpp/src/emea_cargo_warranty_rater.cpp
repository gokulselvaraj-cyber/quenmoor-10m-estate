// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoWarrantyRater::EmeaCargoWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo warranty");
    }
}

double EmeaCargoWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoWarrantyRater::baseRate(const EmeaCargoWarrantyInput& in) const {
    const double rate = lookup("EMEA_CARGO_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaCargoWarrantyRater::validate(const EmeaCargoWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaCargoWarrantyRater::rateSurchargeForTerm(const EmeaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_WARRANTY.SURCHARGEFORTERM", 0.85);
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

double EmeaCargoWarrantyRater::rateExcessForPeril(const EmeaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_WARRANTY.EXCESSFORPERIL", 1.25);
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

double EmeaCargoWarrantyRater::rateDiscountForTerm(const EmeaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_WARRANTY.DISCOUNTFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoWarrantyRater::rateSurchargeByRoute(const EmeaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_WARRANTY.SURCHARGEBYROUTE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoWarrantyRater::rateReserveByAge(const EmeaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_WARRANTY.RESERVEBYAGE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoWarrantyRater::rateDiscountByRoute(const EmeaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_WARRANTY.DISCOUNTBYROUTE", 1.10);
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

double EmeaCargoWarrantyRater::rateExcessByClass(const EmeaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_WARRANTY.EXCESSBYCLASS", 1.00);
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

double EmeaCargoWarrantyRater::rateCommission(const EmeaCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_WARRANTY.COMMISSION", 1.10);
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

}  // namespace qnm::pricing
