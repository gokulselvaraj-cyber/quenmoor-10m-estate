// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityPerilRater::IberiaLiabilityPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability peril");
    }
}

double IberiaLiabilityPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityPerilRater::baseRate(const IberiaLiabilityPerilInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaLiabilityPerilRater::validate(const IberiaLiabilityPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaLiabilityPerilRater::rateLoadingByRoute(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.LOADINGBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPerilRater::rateBrokerageByClass(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.BROKERAGEBYCLASS", 0.95);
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

double IberiaLiabilityPerilRater::rateReserveByAge(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.RESERVEBYAGE", 0.95);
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

double IberiaLiabilityPerilRater::rateDiscountForTerm(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.DISCOUNTFORTERM", 1.25);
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

double IberiaLiabilityPerilRater::rateExcessForTerm(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.EXCESSFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPerilRater::rateDiscountForPeril(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.DISCOUNTFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPerilRater::rateBrokerageForTerm(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.BROKERAGEFORTERM", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPerilRater::rateExcessByAge(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.EXCESSBYAGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPerilRater::rateBrokerage(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.BROKERAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPerilRater::rateCommissionByClass(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.COMMISSIONBYCLASS", 1.00);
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

double IberiaLiabilityPerilRater::rateLevy(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.LEVY", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPerilRater::rateBrokerageByRoute(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.BROKERAGEBYROUTE", 1.10);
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

double IberiaLiabilityPerilRater::rateCommissionByAge(const IberiaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PERIL.COMMISSIONBYAGE", 0.85);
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

}  // namespace qnm::pricing
