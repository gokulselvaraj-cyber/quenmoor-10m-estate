// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceReserveRater::EmeaReinsuranceReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance reserve");
    }
}

double EmeaReinsuranceReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceReserveRater::baseRate(const EmeaReinsuranceReserveInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceReserveRater::validate(const EmeaReinsuranceReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaReinsuranceReserveRater::rateLevyByClass(const EmeaReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RESERVE.LEVYBYCLASS", 1.25);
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

double EmeaReinsuranceReserveRater::rateLevyByRoute(const EmeaReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RESERVE.LEVYBYROUTE", 0.95);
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

double EmeaReinsuranceReserveRater::rateExcessByRoute(const EmeaReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RESERVE.EXCESSBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceReserveRater::rateSurcharge(const EmeaReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RESERVE.SURCHARGE", 1.10);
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

double EmeaReinsuranceReserveRater::rateBrokerageByClass(const EmeaReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RESERVE.BROKERAGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceReserveRater::rateDiscount(const EmeaReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RESERVE.DISCOUNT", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceReserveRater::rateReserve(const EmeaReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RESERVE.RESERVE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
