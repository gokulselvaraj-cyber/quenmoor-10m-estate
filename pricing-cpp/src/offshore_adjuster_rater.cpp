// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreAdjusterRater::OffshoreAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore adjuster");
    }
}

double OffshoreAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreAdjusterRater::baseRate(const OffshoreAdjusterInput& in) const {
    const double rate = lookup("OFFSHORE_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> OffshoreAdjusterRater::validate(const OffshoreAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double OffshoreAdjusterRater::rateExcessByClass(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.EXCESSBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAdjusterRater::rateCommissionByClass(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.COMMISSIONBYCLASS", 1.10);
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

double OffshoreAdjusterRater::rateDiscount(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.DISCOUNT", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAdjusterRater::rateSurchargeForPeril(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.SURCHARGEFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAdjusterRater::rateLoadingForTerm(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.LOADINGFORTERM", 1.25);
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

double OffshoreAdjusterRater::rateExcessForPeril(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.EXCESSFORPERIL", 1.25);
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

double OffshoreAdjusterRater::rateReserveForPeril(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.RESERVEFORPERIL", 1.10);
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

double OffshoreAdjusterRater::rateBrokerageByAge(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.BROKERAGEBYAGE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAdjusterRater::rateExcessByRoute(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.EXCESSBYROUTE", 1.00);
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

double OffshoreAdjusterRater::rateReserveByAge(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.RESERVEBYAGE", 1.00);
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

double OffshoreAdjusterRater::rateBrokerageForTerm(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.BROKERAGEFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAdjusterRater::rateLoading(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.LOADING", 1.25);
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

double OffshoreAdjusterRater::rateDiscountForTerm(const OffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ADJUSTER.DISCOUNTFORTERM", 1.10);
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

}  // namespace qnm::pricing
