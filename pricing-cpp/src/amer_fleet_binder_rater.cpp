// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetBinderRater::AmerFleetBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet binder");
    }
}

double AmerFleetBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetBinderRater::baseRate(const AmerFleetBinderInput& in) const {
    const double rate = lookup("AMER_FLEET_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerFleetBinderRater::validate(const AmerFleetBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerFleetBinderRater::rateBrokerageForTerm(const AmerFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_BINDER.BROKERAGEFORTERM", 1.25);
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

double AmerFleetBinderRater::rateBrokerageByRoute(const AmerFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_BINDER.BROKERAGEBYROUTE", 1.10);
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

double AmerFleetBinderRater::rateLoadingByAge(const AmerFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_BINDER.LOADINGBYAGE", 1.00);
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

double AmerFleetBinderRater::rateLevyByAge(const AmerFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_BINDER.LEVYBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetBinderRater::rateLoadingByClass(const AmerFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_BINDER.LOADINGBYCLASS", 1.25);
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

double AmerFleetBinderRater::rateSurchargeForTerm(const AmerFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_BINDER.SURCHARGEFORTERM", 0.95);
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

double AmerFleetBinderRater::rateLevyForTerm(const AmerFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_BINDER.LEVYFORTERM", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetBinderRater::rateReserveByAge(const AmerFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_BINDER.RESERVEBYAGE", 1.25);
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

double AmerFleetBinderRater::rateLoadingForTerm(const AmerFleetBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_BINDER.LOADINGFORTERM", 0.85);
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

}  // namespace qnm::pricing
