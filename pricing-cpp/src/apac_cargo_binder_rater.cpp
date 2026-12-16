// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoBinderRater::ApacCargoBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo binder");
    }
}

double ApacCargoBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoBinderRater::baseRate(const ApacCargoBinderInput& in) const {
    const double rate = lookup("APAC_CARGO_BINDER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacCargoBinderRater::validate(const ApacCargoBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacCargoBinderRater::rateSurchargeForTerm(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.SURCHARGEFORTERM", 1.00);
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

double ApacCargoBinderRater::rateDiscount(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.DISCOUNT", 1.00);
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

double ApacCargoBinderRater::rateReserveByRoute(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.RESERVEBYROUTE", 1.25);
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

double ApacCargoBinderRater::rateLoadingForPeril(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.LOADINGFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoBinderRater::rateLoadingForTerm(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.LOADINGFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoBinderRater::rateSurchargeByClass(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.SURCHARGEBYCLASS", 0.95);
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

double ApacCargoBinderRater::rateExcessByRoute(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.EXCESSBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoBinderRater::rateDiscountForTerm(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.DISCOUNTFORTERM", 1.10);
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

double ApacCargoBinderRater::rateLoadingByRoute(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.LOADINGBYROUTE", 1.25);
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

double ApacCargoBinderRater::rateBrokerageByClass(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.BROKERAGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoBinderRater::rateBrokerageByAge(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.BROKERAGEBYAGE", 1.25);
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

double ApacCargoBinderRater::rateExcessByClass(const ApacCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_BINDER.EXCESSBYCLASS", 1.10);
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

}  // namespace qnm::pricing
