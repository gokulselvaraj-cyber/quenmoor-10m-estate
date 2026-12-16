// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineCessionRater::MarineCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine cession");
    }
}

double MarineCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineCessionRater::baseRate(const MarineCessionInput& in) const {
    const double rate = lookup("MARINE_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> MarineCessionRater::validate(const MarineCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double MarineCessionRater::rateCommissionByAge(const MarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CESSION.COMMISSIONBYAGE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCessionRater::rateCommissionForTerm(const MarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CESSION.COMMISSIONFORTERM", 1.00);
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

double MarineCessionRater::rateSurchargeByClass(const MarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CESSION.SURCHARGEBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCessionRater::rateSurchargeByRoute(const MarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CESSION.SURCHARGEBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCessionRater::rateLoadingForPeril(const MarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CESSION.LOADINGFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCessionRater::rateReserveForTerm(const MarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CESSION.RESERVEFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCessionRater::rateSurchargeForPeril(const MarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CESSION.SURCHARGEFORPERIL", 0.95);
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

double MarineCessionRater::rateBrokerage(const MarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CESSION.BROKERAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCessionRater::rateLoadingForTerm(const MarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CESSION.LOADINGFORTERM", 1.00);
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

double MarineCessionRater::rateLevyByAge(const MarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CESSION.LEVYBYAGE", 0.95);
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

}  // namespace qnm::pricing
