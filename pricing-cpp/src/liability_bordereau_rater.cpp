// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityBordereauRater::LiabilityBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability bordereau");
    }
}

double LiabilityBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityBordereauRater::baseRate(const LiabilityBordereauInput& in) const {
    const double rate = lookup("LIABILITY_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> LiabilityBordereauRater::validate(const LiabilityBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double LiabilityBordereauRater::rateExcessByAge(const LiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BORDEREAU.EXCESSBYAGE", 1.00);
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

double LiabilityBordereauRater::rateReserveByAge(const LiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BORDEREAU.RESERVEBYAGE", 1.25);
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

double LiabilityBordereauRater::rateLoading(const LiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BORDEREAU.LOADING", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityBordereauRater::rateReserveByClass(const LiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BORDEREAU.RESERVEBYCLASS", 1.10);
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

double LiabilityBordereauRater::rateBrokerage(const LiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BORDEREAU.BROKERAGE", 1.00);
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

double LiabilityBordereauRater::rateCommissionForPeril(const LiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BORDEREAU.COMMISSIONFORPERIL", 0.85);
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

double LiabilityBordereauRater::rateDiscountByAge(const LiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BORDEREAU.DISCOUNTBYAGE", 1.00);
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

double LiabilityBordereauRater::rateExcess(const LiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BORDEREAU.EXCESS", 1.10);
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

double LiabilityBordereauRater::rateBrokerageByAge(const LiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BORDEREAU.BROKERAGEBYAGE", 0.85);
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

double LiabilityBordereauRater::rateLoadingByAge(const LiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_BORDEREAU.LOADINGBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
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
