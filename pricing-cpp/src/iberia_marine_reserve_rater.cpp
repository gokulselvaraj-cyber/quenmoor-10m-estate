// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineReserveRater::IberiaMarineReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine reserve");
    }
}

double IberiaMarineReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineReserveRater::baseRate(const IberiaMarineReserveInput& in) const {
    const double rate = lookup("IBERIA_MARINE_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaMarineReserveRater::validate(const IberiaMarineReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaMarineReserveRater::rateReserveByClass(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.RESERVEBYCLASS", 0.85);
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

double IberiaMarineReserveRater::rateLoadingByClass(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.LOADINGBYCLASS", 1.10);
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

double IberiaMarineReserveRater::rateBrokerage(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.BROKERAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineReserveRater::rateSurchargeForPeril(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.SURCHARGEFORPERIL", 0.85);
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

double IberiaMarineReserveRater::rateLevy(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.LEVY", 0.95);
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

double IberiaMarineReserveRater::rateCommissionByClass(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.COMMISSIONBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineReserveRater::rateLoadingByAge(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.LOADINGBYAGE", 0.85);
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

double IberiaMarineReserveRater::rateReserveByAge(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.RESERVEBYAGE", 1.10);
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

double IberiaMarineReserveRater::rateSurchargeByRoute(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.SURCHARGEBYROUTE", 0.95);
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

double IberiaMarineReserveRater::rateBrokerageForPeril(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.BROKERAGEFORPERIL", 1.10);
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

double IberiaMarineReserveRater::rateReserve(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.RESERVE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineReserveRater::rateCommissionForPeril(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.COMMISSIONFORPERIL", 0.85);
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

double IberiaMarineReserveRater::rateDiscountByClass(const IberiaMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RESERVE.DISCOUNTBYCLASS", 0.85);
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

}  // namespace qnm::pricing
