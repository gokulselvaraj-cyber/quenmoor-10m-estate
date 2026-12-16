// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshorePortRater::GulfOffshorePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore port");
    }
}

double GulfOffshorePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshorePortRater::baseRate(const GulfOffshorePortInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfOffshorePortRater::validate(const GulfOffshorePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfOffshorePortRater::rateBrokerage(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.BROKERAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePortRater::rateSurchargeForPeril(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.SURCHARGEFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePortRater::rateLoadingByAge(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.LOADINGBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePortRater::rateCommissionForTerm(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.COMMISSIONFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePortRater::rateBrokerageByClass(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.BROKERAGEBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePortRater::rateBrokerageForPeril(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.BROKERAGEFORPERIL", 1.25);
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

double GulfOffshorePortRater::rateExcess(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.EXCESS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePortRater::rateExcessForPeril(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.EXCESSFORPERIL", 0.85);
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

double GulfOffshorePortRater::rateDiscountForTerm(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.DISCOUNTFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePortRater::rateLevy(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.LEVY", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePortRater::rateDiscountByAge(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.DISCOUNTBYAGE", 1.10);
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

double GulfOffshorePortRater::rateExcessByAge(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.EXCESSBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshorePortRater::rateLevyByRoute(const GulfOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_PORT.LEVYBYROUTE", 1.00);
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

}  // namespace qnm::pricing
