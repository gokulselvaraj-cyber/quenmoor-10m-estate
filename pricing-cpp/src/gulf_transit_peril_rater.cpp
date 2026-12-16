// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitPerilRater::GulfTransitPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit peril");
    }
}

double GulfTransitPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitPerilRater::baseRate(const GulfTransitPerilInput& in) const {
    const double rate = lookup("GULF_TRANSIT_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfTransitPerilRater::validate(const GulfTransitPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double GulfTransitPerilRater::rateBrokerageForTerm(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.BROKERAGEFORTERM", 0.85);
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

double GulfTransitPerilRater::rateSurcharge(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.SURCHARGE", 0.95);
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

double GulfTransitPerilRater::rateReserveByAge(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.RESERVEBYAGE", 0.85);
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

double GulfTransitPerilRater::rateExcess(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.EXCESS", 1.25);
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

double GulfTransitPerilRater::rateCommissionByRoute(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.COMMISSIONBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPerilRater::rateReserveForTerm(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.RESERVEFORTERM", 1.25);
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

double GulfTransitPerilRater::rateLevyByRoute(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.LEVYBYROUTE", 1.10);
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

double GulfTransitPerilRater::rateReserveByClass(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.RESERVEBYCLASS", 1.25);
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

double GulfTransitPerilRater::rateDiscountForPeril(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPerilRater::rateSurchargeByAge(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.SURCHARGEBYAGE", 0.95);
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

double GulfTransitPerilRater::rateLevyForTerm(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.LEVYFORTERM", 0.95);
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

double GulfTransitPerilRater::rateLoadingByClass(const GulfTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_PERIL.LOADINGBYCLASS", 1.00);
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

}  // namespace qnm::pricing
