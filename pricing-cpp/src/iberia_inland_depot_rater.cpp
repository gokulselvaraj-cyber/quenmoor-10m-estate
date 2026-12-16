// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandDepotRater::IberiaInlandDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland depot");
    }
}

double IberiaInlandDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandDepotRater::baseRate(const IberiaInlandDepotInput& in) const {
    const double rate = lookup("IBERIA_INLAND_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaInlandDepotRater::validate(const IberiaInlandDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaInlandDepotRater::rateCommissionByAge(const IberiaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEPOT.COMMISSIONBYAGE", 1.25);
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

double IberiaInlandDepotRater::rateCommissionByRoute(const IberiaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEPOT.COMMISSIONBYROUTE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandDepotRater::rateLoadingByRoute(const IberiaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEPOT.LOADINGBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandDepotRater::rateExcess(const IberiaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEPOT.EXCESS", 1.25);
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

}  // namespace qnm::pricing
