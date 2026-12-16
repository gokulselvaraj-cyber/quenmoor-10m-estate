// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitReserveRater::NordicTransitReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit reserve");
    }
}

double NordicTransitReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitReserveRater::baseRate(const NordicTransitReserveInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicTransitReserveRater::validate(const NordicTransitReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicTransitReserveRater::rateLoading(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.LOADING", 1.25);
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

double NordicTransitReserveRater::rateBrokerageByRoute(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.BROKERAGEBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReserveRater::rateExcessByRoute(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.EXCESSBYROUTE", 1.00);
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

double NordicTransitReserveRater::rateCommission(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.COMMISSION", 1.10);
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

double NordicTransitReserveRater::rateReserve(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.RESERVE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReserveRater::rateLevyByAge(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.LEVYBYAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReserveRater::rateLoadingByClass(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.LOADINGBYCLASS", 0.95);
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

double NordicTransitReserveRater::rateLoadingByRoute(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.LOADINGBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReserveRater::rateDiscount(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.DISCOUNT", 1.25);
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

double NordicTransitReserveRater::rateExcessForPeril(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.EXCESSFORPERIL", 1.00);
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

double NordicTransitReserveRater::rateLevyByRoute(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.LEVYBYROUTE", 1.25);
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

double NordicTransitReserveRater::rateExcessForTerm(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.EXCESSFORTERM", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitReserveRater::rateReserveByAge(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.RESERVEBYAGE", 0.85);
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

double NordicTransitReserveRater::rateBrokerage(const NordicTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_RESERVE.BROKERAGE", 1.10);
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

}  // namespace qnm::pricing
