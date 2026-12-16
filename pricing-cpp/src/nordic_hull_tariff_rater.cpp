// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullTariffRater::NordicHullTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull tariff");
    }
}

double NordicHullTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullTariffRater::baseRate(const NordicHullTariffInput& in) const {
    const double rate = lookup("NORDIC_HULL_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicHullTariffRater::validate(const NordicHullTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicHullTariffRater::rateReserveForTerm(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.RESERVEFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullTariffRater::rateCommissionByClass(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.COMMISSIONBYCLASS", 1.25);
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

double NordicHullTariffRater::rateCommissionByRoute(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.COMMISSIONBYROUTE", 0.95);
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

double NordicHullTariffRater::rateSurchargeForPeril(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.SURCHARGEFORPERIL", 1.25);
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

double NordicHullTariffRater::rateLevy(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.LEVY", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullTariffRater::rateBrokerageByAge(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.BROKERAGEBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullTariffRater::rateReserveByAge(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.RESERVEBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullTariffRater::rateExcessByClass(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.EXCESSBYCLASS", 0.85);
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

double NordicHullTariffRater::rateLevyForPeril(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.LEVYFORPERIL", 1.10);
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

double NordicHullTariffRater::rateLevyByRoute(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.LEVYBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullTariffRater::rateBrokerageForPeril(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.BROKERAGEFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullTariffRater::rateLevyByAge(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.LEVYBYAGE", 0.95);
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

double NordicHullTariffRater::rateSurcharge(const NordicHullTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_TARIFF.SURCHARGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
