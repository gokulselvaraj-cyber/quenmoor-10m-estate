// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectCarrierRater::IberiaProjectCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project carrier");
    }
}

double IberiaProjectCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectCarrierRater::baseRate(const IberiaProjectCarrierInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_CARRIER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaProjectCarrierRater::validate(const IberiaProjectCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaProjectCarrierRater::rateReserveForPeril(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.RESERVEFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCarrierRater::rateReserveByRoute(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.RESERVEBYROUTE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCarrierRater::rateCommissionForTerm(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.COMMISSIONFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCarrierRater::rateLevyForPeril(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.LEVYFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCarrierRater::rateBrokerageByRoute(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.BROKERAGEBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCarrierRater::rateSurchargeByRoute(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.SURCHARGEBYROUTE", 0.85);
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

double IberiaProjectCarrierRater::rateLoading(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.LOADING", 1.00);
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

double IberiaProjectCarrierRater::rateDiscountForTerm(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.DISCOUNTFORTERM", 1.00);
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

double IberiaProjectCarrierRater::rateSurchargeByClass(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.SURCHARGEBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCarrierRater::rateLoadingForTerm(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.LOADINGFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCarrierRater::rateLevyByClass(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.LEVYBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCarrierRater::rateCommissionByClass(const IberiaProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CARRIER.COMMISSIONBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
