// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetPerilRater::IberiaFleetPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet peril");
    }
}

double IberiaFleetPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetPerilRater::baseRate(const IberiaFleetPerilInput& in) const {
    const double rate = lookup("IBERIA_FLEET_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaFleetPerilRater::validate(const IberiaFleetPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaFleetPerilRater::rateCommissionByClass(const IberiaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PERIL.COMMISSIONBYCLASS", 1.00);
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

double IberiaFleetPerilRater::rateReserveForPeril(const IberiaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PERIL.RESERVEFORPERIL", 1.00);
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

double IberiaFleetPerilRater::rateExcessByAge(const IberiaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PERIL.EXCESSBYAGE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPerilRater::rateExcessByClass(const IberiaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PERIL.EXCESSBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPerilRater::rateLoading(const IberiaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PERIL.LOADING", 1.10);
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

double IberiaFleetPerilRater::rateLevyForTerm(const IberiaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PERIL.LEVYFORTERM", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPerilRater::rateLoadingByRoute(const IberiaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PERIL.LOADINGBYROUTE", 1.10);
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

double IberiaFleetPerilRater::rateBrokerageByClass(const IberiaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PERIL.BROKERAGEBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPerilRater::rateSurchargeByClass(const IberiaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PERIL.SURCHARGEBYCLASS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPerilRater::rateLevyByRoute(const IberiaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PERIL.LEVYBYROUTE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
