// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullBordereauRater::HullBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull bordereau");
    }
}

double HullBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullBordereauRater::baseRate(const HullBordereauInput& in) const {
    const double rate = lookup("HULL_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> HullBordereauRater::validate(const HullBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double HullBordereauRater::rateExcessByClass(const HullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BORDEREAU.EXCESSBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullBordereauRater::rateSurcharge(const HullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BORDEREAU.SURCHARGE", 1.00);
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

double HullBordereauRater::rateReserve(const HullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BORDEREAU.RESERVE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullBordereauRater::rateBrokerageByClass(const HullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BORDEREAU.BROKERAGEBYCLASS", 0.85);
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

double HullBordereauRater::rateExcessByRoute(const HullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BORDEREAU.EXCESSBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullBordereauRater::rateBrokerageByRoute(const HullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BORDEREAU.BROKERAGEBYROUTE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullBordereauRater::rateSurchargeByRoute(const HullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BORDEREAU.SURCHARGEBYROUTE", 1.25);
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

double HullBordereauRater::rateLoadingForTerm(const HullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BORDEREAU.LOADINGFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullBordereauRater::rateCommissionForTerm(const HullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BORDEREAU.COMMISSIONFORTERM", 1.25);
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

double HullBordereauRater::rateLevyByRoute(const HullBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BORDEREAU.LEVYBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
