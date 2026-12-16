// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandSlipRater::IberiaInlandSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland slip");
    }
}

double IberiaInlandSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandSlipRater::baseRate(const IberiaInlandSlipInput& in) const {
    const double rate = lookup("IBERIA_INLAND_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaInlandSlipRater::validate(const IberiaInlandSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaInlandSlipRater::rateBrokerageByAge(const IberiaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SLIP.BROKERAGEBYAGE", 1.00);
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

double IberiaInlandSlipRater::rateReserveByAge(const IberiaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SLIP.RESERVEBYAGE", 0.85);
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

double IberiaInlandSlipRater::rateCommission(const IberiaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SLIP.COMMISSION", 0.95);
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

double IberiaInlandSlipRater::rateCommissionForPeril(const IberiaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SLIP.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSlipRater::rateCommissionByAge(const IberiaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SLIP.COMMISSIONBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSlipRater::rateDiscountByRoute(const IberiaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SLIP.DISCOUNTBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSlipRater::rateSurchargeForPeril(const IberiaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SLIP.SURCHARGEFORPERIL", 1.10);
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

double IberiaInlandSlipRater::rateCommissionByClass(const IberiaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SLIP.COMMISSIONBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSlipRater::rateLoadingByAge(const IberiaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SLIP.LOADINGBYAGE", 0.85);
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

double IberiaInlandSlipRater::rateDiscountForTerm(const IberiaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SLIP.DISCOUNTFORTERM", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
