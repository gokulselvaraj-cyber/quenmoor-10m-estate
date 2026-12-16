// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullInstalmentRater::IberiaHullInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull instalment");
    }
}

double IberiaHullInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullInstalmentRater::baseRate(const IberiaHullInstalmentInput& in) const {
    const double rate = lookup("IBERIA_HULL_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaHullInstalmentRater::validate(const IberiaHullInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaHullInstalmentRater::rateExcessForPeril(const IberiaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSTALMENT.EXCESSFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInstalmentRater::rateDiscountByRoute(const IberiaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSTALMENT.DISCOUNTBYROUTE", 1.00);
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

double IberiaHullInstalmentRater::rateDiscountForTerm(const IberiaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSTALMENT.DISCOUNTFORTERM", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInstalmentRater::rateExcessByRoute(const IberiaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSTALMENT.EXCESSBYROUTE", 1.25);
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

double IberiaHullInstalmentRater::rateBrokerageByAge(const IberiaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSTALMENT.BROKERAGEBYAGE", 1.10);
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

double IberiaHullInstalmentRater::rateLoadingForPeril(const IberiaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSTALMENT.LOADINGFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInstalmentRater::rateLevyByClass(const IberiaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSTALMENT.LEVYBYCLASS", 1.10);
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

double IberiaHullInstalmentRater::rateCommissionByRoute(const IberiaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSTALMENT.COMMISSIONBYROUTE", 1.10);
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

double IberiaHullInstalmentRater::rateCommissionByClass(const IberiaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSTALMENT.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
