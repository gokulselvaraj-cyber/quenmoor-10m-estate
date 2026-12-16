// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineCommissionRater::IberiaMarineCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine commission");
    }
}

double IberiaMarineCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineCommissionRater::baseRate(const IberiaMarineCommissionInput& in) const {
    const double rate = lookup("IBERIA_MARINE_COMMISSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaMarineCommissionRater::validate(const IberiaMarineCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double IberiaMarineCommissionRater::rateLevyForPeril(const IberiaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COMMISSION.LEVYFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCommissionRater::rateDiscount(const IberiaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COMMISSION.DISCOUNT", 1.00);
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

double IberiaMarineCommissionRater::rateDiscountForPeril(const IberiaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COMMISSION.DISCOUNTFORPERIL", 1.10);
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

double IberiaMarineCommissionRater::rateReserveByAge(const IberiaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COMMISSION.RESERVEBYAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCommissionRater::rateReserveByRoute(const IberiaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COMMISSION.RESERVEBYROUTE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCommissionRater::rateSurchargeForTerm(const IberiaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COMMISSION.SURCHARGEFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCommissionRater::rateExcessForPeril(const IberiaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COMMISSION.EXCESSFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCommissionRater::rateDiscountByRoute(const IberiaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COMMISSION.DISCOUNTBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCommissionRater::rateBrokerageByAge(const IberiaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COMMISSION.BROKERAGEBYAGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCommissionRater::rateCommissionByAge(const IberiaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_COMMISSION.COMMISSIONBYAGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
