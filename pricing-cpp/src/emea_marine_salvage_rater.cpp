// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineSalvageRater::EmeaMarineSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine salvage");
    }
}

double EmeaMarineSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineSalvageRater::baseRate(const EmeaMarineSalvageInput& in) const {
    const double rate = lookup("EMEA_MARINE_SALVAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaMarineSalvageRater::validate(const EmeaMarineSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaMarineSalvageRater::rateLoadingByRoute(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.LOADINGBYROUTE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSalvageRater::rateCommissionByClass(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.COMMISSIONBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSalvageRater::rateBrokerageByRoute(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.BROKERAGEBYROUTE", 1.10);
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

double EmeaMarineSalvageRater::rateCommissionForTerm(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.COMMISSIONFORTERM", 0.85);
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

double EmeaMarineSalvageRater::rateReserveByRoute(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.RESERVEBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSalvageRater::rateExcessByRoute(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.EXCESSBYROUTE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSalvageRater::rateLevyByAge(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.LEVYBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineSalvageRater::rateBrokerage(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.BROKERAGE", 1.25);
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

double EmeaMarineSalvageRater::rateReserve(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.RESERVE", 0.95);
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

double EmeaMarineSalvageRater::rateBrokerageByAge(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.BROKERAGEBYAGE", 1.25);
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

double EmeaMarineSalvageRater::rateReserveByAge(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.RESERVEBYAGE", 0.95);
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

double EmeaMarineSalvageRater::rateExcessForPeril(const EmeaMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_SALVAGE.EXCESSFORPERIL", 1.00);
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

}  // namespace qnm::pricing
