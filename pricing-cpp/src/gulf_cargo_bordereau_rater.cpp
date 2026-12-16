// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoBordereauRater::GulfCargoBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo bordereau");
    }
}

double GulfCargoBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoBordereauRater::baseRate(const GulfCargoBordereauInput& in) const {
    const double rate = lookup("GULF_CARGO_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfCargoBordereauRater::validate(const GulfCargoBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfCargoBordereauRater::rateDiscount(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.DISCOUNT", 0.85);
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

double GulfCargoBordereauRater::rateExcessForTerm(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.EXCESSFORTERM", 0.85);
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

double GulfCargoBordereauRater::rateCommissionByRoute(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.COMMISSIONBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoBordereauRater::rateDiscountForTerm(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.DISCOUNTFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoBordereauRater::rateSurchargeForTerm(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.SURCHARGEFORTERM", 1.00);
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

double GulfCargoBordereauRater::rateReserveByAge(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.RESERVEBYAGE", 1.00);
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

double GulfCargoBordereauRater::rateCommissionByClass(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.COMMISSIONBYCLASS", 1.10);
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

double GulfCargoBordereauRater::rateCommission(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.COMMISSION", 0.85);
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

double GulfCargoBordereauRater::rateBrokerageForTerm(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.BROKERAGEFORTERM", 0.85);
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

double GulfCargoBordereauRater::rateLevyByAge(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.LEVYBYAGE", 1.10);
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

double GulfCargoBordereauRater::rateBrokerageByAge(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.BROKERAGEBYAGE", 0.85);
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

double GulfCargoBordereauRater::rateDiscountByAge(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.DISCOUNTBYAGE", 1.10);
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

double GulfCargoBordereauRater::rateDiscountByClass(const GulfCargoBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_BORDEREAU.DISCOUNTBYCLASS", 0.85);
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

}  // namespace qnm::pricing
