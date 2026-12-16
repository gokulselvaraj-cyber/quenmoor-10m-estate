// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullAccumulationRater::NordicHullAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull accumulation");
    }
}

double NordicHullAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullAccumulationRater::baseRate(const NordicHullAccumulationInput& in) const {
    const double rate = lookup("NORDIC_HULL_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicHullAccumulationRater::validate(const NordicHullAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicHullAccumulationRater::rateCommissionByRoute(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.COMMISSIONBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullAccumulationRater::rateSurcharge(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.SURCHARGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullAccumulationRater::rateExcessByRoute(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.EXCESSBYROUTE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullAccumulationRater::rateExcess(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.EXCESS", 1.25);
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

double NordicHullAccumulationRater::rateReserveByAge(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.RESERVEBYAGE", 0.95);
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

double NordicHullAccumulationRater::rateReserveForPeril(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.RESERVEFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullAccumulationRater::rateBrokerageByClass(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.BROKERAGEBYCLASS", 0.85);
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

double NordicHullAccumulationRater::rateCommissionByAge(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.COMMISSIONBYAGE", 1.10);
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

double NordicHullAccumulationRater::rateExcessByAge(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.EXCESSBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullAccumulationRater::rateLevyByAge(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.LEVYBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullAccumulationRater::rateLoadingForPeril(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.LOADINGFORPERIL", 0.95);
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

double NordicHullAccumulationRater::rateLevyForPeril(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.LEVYFORPERIL", 1.25);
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

double NordicHullAccumulationRater::rateCommissionByClass(const NordicHullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ACCUMULATION.COMMISSIONBYCLASS", 0.95);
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

}  // namespace qnm::pricing
