// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullContainerRater::ApacHullContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull container");
    }
}

double ApacHullContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullContainerRater::baseRate(const ApacHullContainerInput& in) const {
    const double rate = lookup("APAC_HULL_CONTAINER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacHullContainerRater::validate(const ApacHullContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacHullContainerRater::rateCommissionForTerm(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.COMMISSIONFORTERM", 1.00);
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

double ApacHullContainerRater::rateLoadingByRoute(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.LOADINGBYROUTE", 0.85);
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

double ApacHullContainerRater::rateDiscountByAge(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.DISCOUNTBYAGE", 0.85);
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

double ApacHullContainerRater::rateCommissionForPeril(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.COMMISSIONFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullContainerRater::rateBrokerageForPeril(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.BROKERAGEFORPERIL", 1.25);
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

double ApacHullContainerRater::rateReserveByAge(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.RESERVEBYAGE", 0.95);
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

double ApacHullContainerRater::rateCommission(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.COMMISSION", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullContainerRater::rateExcessForTerm(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.EXCESSFORTERM", 0.85);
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

double ApacHullContainerRater::rateExcessByClass(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.EXCESSBYCLASS", 0.85);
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

double ApacHullContainerRater::rateReserve(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.RESERVE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullContainerRater::rateLevyByRoute(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.LEVYBYROUTE", 0.85);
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

double ApacHullContainerRater::rateBrokerageByAge(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.BROKERAGEBYAGE", 0.85);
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

double ApacHullContainerRater::rateDiscountForPeril(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullContainerRater::rateSurchargeByRoute(const ApacHullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CONTAINER.SURCHARGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
