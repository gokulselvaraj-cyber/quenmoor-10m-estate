// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandCessionRater::InlandCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland cession");
    }
}

double InlandCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandCessionRater::baseRate(const InlandCessionInput& in) const {
    const double rate = lookup("INLAND_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> InlandCessionRater::validate(const InlandCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double InlandCessionRater::rateExcess(const InlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CESSION.EXCESS", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCessionRater::rateBrokerageForPeril(const InlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CESSION.BROKERAGEFORPERIL", 0.85);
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

double InlandCessionRater::rateCommissionForPeril(const InlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CESSION.COMMISSIONFORPERIL", 1.00);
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

double InlandCessionRater::rateSurchargeByRoute(const InlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CESSION.SURCHARGEBYROUTE", 0.95);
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

double InlandCessionRater::rateExcessForPeril(const InlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CESSION.EXCESSFORPERIL", 1.10);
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

double InlandCessionRater::rateDiscount(const InlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CESSION.DISCOUNT", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCessionRater::rateReserveByClass(const InlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CESSION.RESERVEBYCLASS", 1.00);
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

double InlandCessionRater::rateCommissionByAge(const InlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CESSION.COMMISSIONBYAGE", 0.95);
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

double InlandCessionRater::rateExcessByAge(const InlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CESSION.EXCESSBYAGE", 0.85);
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

double InlandCessionRater::rateLevy(const InlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CESSION.LEVY", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCessionRater::rateReserve(const InlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CESSION.RESERVE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
