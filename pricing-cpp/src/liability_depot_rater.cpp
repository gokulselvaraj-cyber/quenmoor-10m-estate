// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityDepotRater::LiabilityDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability depot");
    }
}

double LiabilityDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityDepotRater::baseRate(const LiabilityDepotInput& in) const {
    const double rate = lookup("LIABILITY_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> LiabilityDepotRater::validate(const LiabilityDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double LiabilityDepotRater::rateDiscountForTerm(const LiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEPOT.DISCOUNTFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDepotRater::rateLevyForTerm(const LiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEPOT.LEVYFORTERM", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDepotRater::rateReserveForPeril(const LiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEPOT.RESERVEFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityDepotRater::rateCommissionForPeril(const LiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEPOT.COMMISSIONFORPERIL", 1.00);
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

double LiabilityDepotRater::rateLevyByAge(const LiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DEPOT.LEVYBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
