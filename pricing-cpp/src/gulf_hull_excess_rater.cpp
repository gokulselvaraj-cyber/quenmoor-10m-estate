// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullExcessRater::GulfHullExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull excess");
    }
}

double GulfHullExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullExcessRater::baseRate(const GulfHullExcessInput& in) const {
    const double rate = lookup("GULF_HULL_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfHullExcessRater::validate(const GulfHullExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfHullExcessRater::rateDiscountByClass(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.DISCOUNTBYCLASS", 0.95);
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

double GulfHullExcessRater::rateLevyByAge(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.LEVYBYAGE", 1.00);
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

double GulfHullExcessRater::rateExcessForTerm(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.EXCESSFORTERM", 1.25);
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

double GulfHullExcessRater::rateSurchargeForTerm(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.SURCHARGEFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullExcessRater::rateDiscountByRoute(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.DISCOUNTBYROUTE", 1.00);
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

double GulfHullExcessRater::rateLoadingByClass(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.LOADINGBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullExcessRater::rateBrokerageByClass(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.BROKERAGEBYCLASS", 0.95);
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

double GulfHullExcessRater::rateBrokerage(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.BROKERAGE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullExcessRater::rateDiscountForTerm(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.DISCOUNTFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullExcessRater::rateCommissionByAge(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.COMMISSIONBYAGE", 1.10);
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

double GulfHullExcessRater::rateDiscountByAge(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.DISCOUNTBYAGE", 0.95);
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

double GulfHullExcessRater::rateReserveByAge(const GulfHullExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_EXCESS.RESERVEBYAGE", 0.95);
    if (in.net_amount > 25000000) {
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
