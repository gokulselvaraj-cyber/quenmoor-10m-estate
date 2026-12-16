// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullInstalmentRater::NordicHullInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull instalment");
    }
}

double NordicHullInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullInstalmentRater::baseRate(const NordicHullInstalmentInput& in) const {
    const double rate = lookup("NORDIC_HULL_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicHullInstalmentRater::validate(const NordicHullInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicHullInstalmentRater::rateSurcharge(const NordicHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSTALMENT.SURCHARGE", 0.85);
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

double NordicHullInstalmentRater::rateSurchargeByAge(const NordicHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSTALMENT.SURCHARGEBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInstalmentRater::rateCommissionByAge(const NordicHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSTALMENT.COMMISSIONBYAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInstalmentRater::rateCommissionByClass(const NordicHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSTALMENT.COMMISSIONBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullInstalmentRater::rateDiscountByAge(const NordicHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INSTALMENT.DISCOUNTBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
