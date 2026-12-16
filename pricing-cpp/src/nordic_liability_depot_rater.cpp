// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityDepotRater::NordicLiabilityDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability depot");
    }
}

double NordicLiabilityDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityDepotRater::baseRate(const NordicLiabilityDepotInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicLiabilityDepotRater::validate(const NordicLiabilityDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicLiabilityDepotRater::rateDiscountForTerm(const NordicLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEPOT.DISCOUNTFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDepotRater::rateCommissionByClass(const NordicLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEPOT.COMMISSIONBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDepotRater::rateBrokerage(const NordicLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEPOT.BROKERAGE", 1.10);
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

double NordicLiabilityDepotRater::rateLoading(const NordicLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEPOT.LOADING", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDepotRater::rateSurchargeByRoute(const NordicLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEPOT.SURCHARGEBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDepotRater::rateReserveForTerm(const NordicLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEPOT.RESERVEFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDepotRater::rateLevyForTerm(const NordicLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DEPOT.LEVYFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
