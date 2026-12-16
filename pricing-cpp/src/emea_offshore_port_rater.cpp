// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshorePortRater::EmeaOffshorePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore port");
    }
}

double EmeaOffshorePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshorePortRater::baseRate(const EmeaOffshorePortInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaOffshorePortRater::validate(const EmeaOffshorePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaOffshorePortRater::rateReserveForPeril(const EmeaOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PORT.RESERVEFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePortRater::rateReserve(const EmeaOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PORT.RESERVE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePortRater::rateSurchargeByRoute(const EmeaOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PORT.SURCHARGEBYROUTE", 0.95);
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

double EmeaOffshorePortRater::rateDiscount(const EmeaOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PORT.DISCOUNT", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePortRater::rateBrokerageForTerm(const EmeaOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PORT.BROKERAGEFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePortRater::rateExcessByAge(const EmeaOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PORT.EXCESSBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePortRater::rateLoadingForTerm(const EmeaOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PORT.LOADINGFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePortRater::rateSurchargeByAge(const EmeaOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PORT.SURCHARGEBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePortRater::rateLevyByAge(const EmeaOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PORT.LEVYBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePortRater::rateLoadingByRoute(const EmeaOffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PORT.LOADINGBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
