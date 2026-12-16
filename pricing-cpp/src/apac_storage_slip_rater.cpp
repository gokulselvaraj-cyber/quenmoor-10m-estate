// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageSlipRater::ApacStorageSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage slip");
    }
}

double ApacStorageSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageSlipRater::baseRate(const ApacStorageSlipInput& in) const {
    const double rate = lookup("APAC_STORAGE_SLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacStorageSlipRater::validate(const ApacStorageSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacStorageSlipRater::rateDiscountForTerm(const ApacStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SLIP.DISCOUNTFORTERM", 1.25);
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

double ApacStorageSlipRater::rateExcessByClass(const ApacStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SLIP.EXCESSBYCLASS", 0.85);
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

double ApacStorageSlipRater::rateReserveByRoute(const ApacStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SLIP.RESERVEBYROUTE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSlipRater::rateSurchargeByClass(const ApacStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SLIP.SURCHARGEBYCLASS", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSlipRater::rateSurchargeForTerm(const ApacStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SLIP.SURCHARGEFORTERM", 1.25);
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

double ApacStorageSlipRater::rateExcess(const ApacStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SLIP.EXCESS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSlipRater::rateLevyByRoute(const ApacStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SLIP.LEVYBYROUTE", 0.85);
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

double ApacStorageSlipRater::rateBrokerageForPeril(const ApacStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SLIP.BROKERAGEFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
