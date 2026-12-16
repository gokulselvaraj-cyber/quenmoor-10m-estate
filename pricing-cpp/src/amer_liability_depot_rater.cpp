// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityDepotRater::AmerLiabilityDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability depot");
    }
}

double AmerLiabilityDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityDepotRater::baseRate(const AmerLiabilityDepotInput& in) const {
    const double rate = lookup("AMER_LIABILITY_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerLiabilityDepotRater::validate(const AmerLiabilityDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerLiabilityDepotRater::rateLoadingByAge(const AmerLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEPOT.LOADINGBYAGE", 0.85);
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

double AmerLiabilityDepotRater::rateSurchargeForTerm(const AmerLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEPOT.SURCHARGEFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDepotRater::rateSurchargeByAge(const AmerLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEPOT.SURCHARGEBYAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDepotRater::rateDiscountByRoute(const AmerLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEPOT.DISCOUNTBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDepotRater::rateReserveByClass(const AmerLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEPOT.RESERVEBYCLASS", 1.00);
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

double AmerLiabilityDepotRater::rateDiscount(const AmerLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEPOT.DISCOUNT", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDepotRater::rateReserveByRoute(const AmerLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEPOT.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDepotRater::rateBrokerageByRoute(const AmerLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEPOT.BROKERAGEBYROUTE", 0.95);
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

double AmerLiabilityDepotRater::rateSurchargeForPeril(const AmerLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEPOT.SURCHARGEFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDepotRater::rateBrokerageForPeril(const AmerLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEPOT.BROKERAGEFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
