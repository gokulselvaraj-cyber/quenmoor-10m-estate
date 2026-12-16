// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullEndorsementRater::ApacHullEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull endorsement");
    }
}

double ApacHullEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullEndorsementRater::baseRate(const ApacHullEndorsementInput& in) const {
    const double rate = lookup("APAC_HULL_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacHullEndorsementRater::validate(const ApacHullEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacHullEndorsementRater::rateBrokerageByRoute(const ApacHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ENDORSEMENT.BROKERAGEBYROUTE", 0.95);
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

double ApacHullEndorsementRater::rateBrokerageByAge(const ApacHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ENDORSEMENT.BROKERAGEBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullEndorsementRater::rateLoadingByClass(const ApacHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ENDORSEMENT.LOADINGBYCLASS", 1.00);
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

double ApacHullEndorsementRater::rateLoadingByRoute(const ApacHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ENDORSEMENT.LOADINGBYROUTE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullEndorsementRater::rateCommissionByRoute(const ApacHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ENDORSEMENT.COMMISSIONBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullEndorsementRater::rateReserveByAge(const ApacHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ENDORSEMENT.RESERVEBYAGE", 1.10);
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

double ApacHullEndorsementRater::rateLoading(const ApacHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ENDORSEMENT.LOADING", 0.85);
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

double ApacHullEndorsementRater::rateCommission(const ApacHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ENDORSEMENT.COMMISSION", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullEndorsementRater::rateDiscountByRoute(const ApacHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ENDORSEMENT.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullEndorsementRater::rateExcessByRoute(const ApacHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ENDORSEMENT.EXCESSBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullEndorsementRater::rateDiscount(const ApacHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_ENDORSEMENT.DISCOUNT", 1.25);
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
