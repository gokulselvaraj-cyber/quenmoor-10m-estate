// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitVoyageRater::NordicTransitVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit voyage");
    }
}

double NordicTransitVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitVoyageRater::baseRate(const NordicTransitVoyageInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicTransitVoyageRater::validate(const NordicTransitVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicTransitVoyageRater::rateCommissionByClass(const NordicTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VOYAGE.COMMISSIONBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitVoyageRater::rateDiscountForTerm(const NordicTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VOYAGE.DISCOUNTFORTERM", 0.95);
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

double NordicTransitVoyageRater::rateReserveByRoute(const NordicTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VOYAGE.RESERVEBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitVoyageRater::rateReserveForTerm(const NordicTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VOYAGE.RESERVEFORTERM", 0.85);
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

double NordicTransitVoyageRater::rateBrokerageByClass(const NordicTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VOYAGE.BROKERAGEBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitVoyageRater::rateExcessByRoute(const NordicTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VOYAGE.EXCESSBYROUTE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitVoyageRater::rateLoading(const NordicTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VOYAGE.LOADING", 0.85);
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

double NordicTransitVoyageRater::rateExcess(const NordicTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VOYAGE.EXCESS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitVoyageRater::rateSurchargeByRoute(const NordicTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_VOYAGE.SURCHARGEBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
