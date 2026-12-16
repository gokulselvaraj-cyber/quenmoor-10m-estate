// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceTariffRater::AmerReinsuranceTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance tariff");
    }
}

double AmerReinsuranceTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceTariffRater::baseRate(const AmerReinsuranceTariffInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerReinsuranceTariffRater::validate(const AmerReinsuranceTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerReinsuranceTariffRater::rateDiscountByRoute(const AmerReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TARIFF.DISCOUNTBYROUTE", 1.00);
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

double AmerReinsuranceTariffRater::rateBrokerageByClass(const AmerReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TARIFF.BROKERAGEBYCLASS", 0.95);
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

double AmerReinsuranceTariffRater::rateBrokerageByRoute(const AmerReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TARIFF.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceTariffRater::rateBrokerageForTerm(const AmerReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TARIFF.BROKERAGEFORTERM", 0.95);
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

double AmerReinsuranceTariffRater::rateSurchargeByRoute(const AmerReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TARIFF.SURCHARGEBYROUTE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceTariffRater::rateExcessByAge(const AmerReinsuranceTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TARIFF.EXCESSBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
