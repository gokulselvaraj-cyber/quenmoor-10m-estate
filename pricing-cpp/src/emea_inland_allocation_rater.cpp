// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandAllocationRater::EmeaInlandAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland allocation");
    }
}

double EmeaInlandAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandAllocationRater::baseRate(const EmeaInlandAllocationInput& in) const {
    const double rate = lookup("EMEA_INLAND_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaInlandAllocationRater::validate(const EmeaInlandAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaInlandAllocationRater::rateBrokerageByClass(const EmeaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ALLOCATION.BROKERAGEBYCLASS", 1.00);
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

double EmeaInlandAllocationRater::rateExcessByRoute(const EmeaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ALLOCATION.EXCESSBYROUTE", 1.10);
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

double EmeaInlandAllocationRater::rateLoadingByClass(const EmeaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ALLOCATION.LOADINGBYCLASS", 1.25);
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

double EmeaInlandAllocationRater::rateSurchargeByAge(const EmeaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ALLOCATION.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAllocationRater::rateExcessByAge(const EmeaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ALLOCATION.EXCESSBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAllocationRater::rateBrokerageByRoute(const EmeaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ALLOCATION.BROKERAGEBYROUTE", 0.95);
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

double EmeaInlandAllocationRater::rateDiscount(const EmeaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ALLOCATION.DISCOUNT", 1.00);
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

}  // namespace qnm::pricing
