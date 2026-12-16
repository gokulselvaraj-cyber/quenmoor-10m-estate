// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineAdjusterRater::GulfMarineAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine adjuster");
    }
}

double GulfMarineAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineAdjusterRater::baseRate(const GulfMarineAdjusterInput& in) const {
    const double rate = lookup("GULF_MARINE_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfMarineAdjusterRater::validate(const GulfMarineAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfMarineAdjusterRater::rateReserveByClass(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.RESERVEBYCLASS", 1.25);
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

double GulfMarineAdjusterRater::rateDiscountByAge(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.DISCOUNTBYAGE", 0.95);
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

double GulfMarineAdjusterRater::rateCommissionByClass(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.COMMISSIONBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineAdjusterRater::rateReserveForTerm(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.RESERVEFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineAdjusterRater::rateDiscountForTerm(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.DISCOUNTFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineAdjusterRater::rateCommission(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.COMMISSION", 1.10);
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

double GulfMarineAdjusterRater::rateSurchargeByRoute(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.SURCHARGEBYROUTE", 0.95);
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

double GulfMarineAdjusterRater::rateBrokerage(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.BROKERAGE", 1.10);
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

double GulfMarineAdjusterRater::rateLevyByRoute(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.LEVYBYROUTE", 0.85);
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

double GulfMarineAdjusterRater::rateSurchargeForPeril(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.SURCHARGEFORPERIL", 0.95);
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

double GulfMarineAdjusterRater::rateReserve(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.RESERVE", 1.00);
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

double GulfMarineAdjusterRater::rateExcess(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.EXCESS", 1.25);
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

double GulfMarineAdjusterRater::rateCommissionForTerm(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.COMMISSIONFORTERM", 1.25);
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

double GulfMarineAdjusterRater::rateCommissionByRoute(const GulfMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_ADJUSTER.COMMISSIONBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
