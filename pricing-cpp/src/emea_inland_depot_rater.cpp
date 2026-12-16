// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandDepotRater::EmeaInlandDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland depot");
    }
}

double EmeaInlandDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandDepotRater::baseRate(const EmeaInlandDepotInput& in) const {
    const double rate = lookup("EMEA_INLAND_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaInlandDepotRater::validate(const EmeaInlandDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaInlandDepotRater::rateReserveByAge(const EmeaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEPOT.RESERVEBYAGE", 0.85);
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

double EmeaInlandDepotRater::rateLoadingByAge(const EmeaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEPOT.LOADINGBYAGE", 0.85);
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

double EmeaInlandDepotRater::rateLevyForTerm(const EmeaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEPOT.LEVYFORTERM", 1.25);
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

double EmeaInlandDepotRater::rateDiscountByClass(const EmeaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEPOT.DISCOUNTBYCLASS", 0.95);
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

double EmeaInlandDepotRater::rateCommission(const EmeaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEPOT.COMMISSION", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDepotRater::rateBrokerage(const EmeaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEPOT.BROKERAGE", 1.10);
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

double EmeaInlandDepotRater::rateDiscountByRoute(const EmeaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEPOT.DISCOUNTBYROUTE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDepotRater::rateSurchargeByRoute(const EmeaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEPOT.SURCHARGEBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDepotRater::rateBrokerageByClass(const EmeaInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEPOT.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
