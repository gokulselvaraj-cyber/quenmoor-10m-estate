// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullCommissionRater::NordicHullCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull commission");
    }
}

double NordicHullCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullCommissionRater::baseRate(const NordicHullCommissionInput& in) const {
    const double rate = lookup("NORDIC_HULL_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicHullCommissionRater::validate(const NordicHullCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicHullCommissionRater::rateLoadingByAge(const NordicHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COMMISSION.LOADINGBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCommissionRater::rateBrokerageByRoute(const NordicHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COMMISSION.BROKERAGEBYROUTE", 1.00);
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

double NordicHullCommissionRater::rateCommissionByClass(const NordicHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COMMISSION.COMMISSIONBYCLASS", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCommissionRater::rateExcessByRoute(const NordicHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COMMISSION.EXCESSBYROUTE", 1.25);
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

double NordicHullCommissionRater::rateSurchargeForTerm(const NordicHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COMMISSION.SURCHARGEFORTERM", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCommissionRater::rateExcess(const NordicHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COMMISSION.EXCESS", 1.25);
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

double NordicHullCommissionRater::rateLevyByRoute(const NordicHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COMMISSION.LEVYBYROUTE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCommissionRater::rateLoadingForPeril(const NordicHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_COMMISSION.LOADINGFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
