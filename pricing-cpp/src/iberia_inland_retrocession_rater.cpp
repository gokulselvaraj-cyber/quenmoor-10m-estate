// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandRetrocessionRater::IberiaInlandRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland retrocession");
    }
}

double IberiaInlandRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandRetrocessionRater::baseRate(const IberiaInlandRetrocessionInput& in) const {
    const double rate = lookup("IBERIA_INLAND_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaInlandRetrocessionRater::validate(const IberiaInlandRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaInlandRetrocessionRater::rateSurchargeByAge(const IberiaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RETROCESSION.SURCHARGEBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandRetrocessionRater::rateLoadingForPeril(const IberiaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RETROCESSION.LOADINGFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandRetrocessionRater::rateDiscountForTerm(const IberiaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RETROCESSION.DISCOUNTFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandRetrocessionRater::rateExcessByAge(const IberiaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RETROCESSION.EXCESSBYAGE", 1.00);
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

double IberiaInlandRetrocessionRater::rateBrokerageByClass(const IberiaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RETROCESSION.BROKERAGEBYCLASS", 1.25);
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

double IberiaInlandRetrocessionRater::rateSurchargeForTerm(const IberiaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RETROCESSION.SURCHARGEFORTERM", 1.10);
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

double IberiaInlandRetrocessionRater::rateDiscountByRoute(const IberiaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RETROCESSION.DISCOUNTBYROUTE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandRetrocessionRater::rateReserve(const IberiaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RETROCESSION.RESERVE", 1.10);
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

double IberiaInlandRetrocessionRater::rateLoading(const IberiaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RETROCESSION.LOADING", 0.85);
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

double IberiaInlandRetrocessionRater::rateReserveForPeril(const IberiaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RETROCESSION.RESERVEFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
