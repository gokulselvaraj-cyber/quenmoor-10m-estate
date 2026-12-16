// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitAdjusterRater::GulfTransitAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit adjuster");
    }
}

double GulfTransitAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitAdjusterRater::baseRate(const GulfTransitAdjusterInput& in) const {
    const double rate = lookup("GULF_TRANSIT_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfTransitAdjusterRater::validate(const GulfTransitAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfTransitAdjusterRater::rateDiscountForTerm(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.DISCOUNTFORTERM", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateLoading(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.LOADING", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateSurchargeByClass(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.SURCHARGEBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateReserveByClass(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.RESERVEBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateReserveByRoute(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.RESERVEBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateCommissionByAge(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.COMMISSIONBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateReserveForPeril(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.RESERVEFORPERIL", 0.85);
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

double GulfTransitAdjusterRater::rateLevyByClass(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.LEVYBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateBrokerageByAge(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.BROKERAGEBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateDiscountByRoute(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.DISCOUNTBYROUTE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateLevy(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.LEVY", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateDiscountByAge(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.DISCOUNTBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateBrokerageByRoute(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.BROKERAGEBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitAdjusterRater::rateCommissionByRoute(const GulfTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_ADJUSTER.COMMISSIONBYROUTE", 1.00);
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

}  // namespace qnm::pricing
