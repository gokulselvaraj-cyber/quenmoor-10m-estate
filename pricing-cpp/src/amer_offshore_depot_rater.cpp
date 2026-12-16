// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreDepotRater::AmerOffshoreDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore depot");
    }
}

double AmerOffshoreDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreDepotRater::baseRate(const AmerOffshoreDepotInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerOffshoreDepotRater::validate(const AmerOffshoreDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerOffshoreDepotRater::rateReserveByAge(const AmerOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEPOT.RESERVEBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDepotRater::rateCommission(const AmerOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEPOT.COMMISSION", 1.10);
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

double AmerOffshoreDepotRater::rateLevyByClass(const AmerOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEPOT.LEVYBYCLASS", 1.10);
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

double AmerOffshoreDepotRater::rateBrokerage(const AmerOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEPOT.BROKERAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDepotRater::rateReserveByClass(const AmerOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEPOT.RESERVEBYCLASS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDepotRater::rateSurcharge(const AmerOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEPOT.SURCHARGE", 1.00);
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

double AmerOffshoreDepotRater::rateCommissionByRoute(const AmerOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEPOT.COMMISSIONBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
