// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarinePerilRater::EmeaMarinePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine peril");
    }
}

double EmeaMarinePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarinePerilRater::baseRate(const EmeaMarinePerilInput& in) const {
    const double rate = lookup("EMEA_MARINE_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaMarinePerilRater::validate(const EmeaMarinePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaMarinePerilRater::rateLevyForPeril(const EmeaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PERIL.LEVYFORPERIL", 1.00);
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

double EmeaMarinePerilRater::rateLoadingByClass(const EmeaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PERIL.LOADINGBYCLASS", 1.25);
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

double EmeaMarinePerilRater::rateSurchargeByAge(const EmeaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PERIL.SURCHARGEBYAGE", 1.10);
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

double EmeaMarinePerilRater::rateReserve(const EmeaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PERIL.RESERVE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePerilRater::rateExcessForTerm(const EmeaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PERIL.EXCESSFORTERM", 0.85);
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

double EmeaMarinePerilRater::rateReserveByRoute(const EmeaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PERIL.RESERVEBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePerilRater::rateLoading(const EmeaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PERIL.LOADING", 0.95);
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

double EmeaMarinePerilRater::rateDiscountForTerm(const EmeaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PERIL.DISCOUNTFORTERM", 1.10);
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

double EmeaMarinePerilRater::rateCommission(const EmeaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PERIL.COMMISSION", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarinePerilRater::rateExcessForPeril(const EmeaMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_PERIL.EXCESSFORPERIL", 0.95);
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

}  // namespace qnm::pricing
