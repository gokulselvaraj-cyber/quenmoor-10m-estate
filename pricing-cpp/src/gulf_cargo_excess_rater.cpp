// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoExcessRater::GulfCargoExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo excess");
    }
}

double GulfCargoExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoExcessRater::baseRate(const GulfCargoExcessInput& in) const {
    const double rate = lookup("GULF_CARGO_EXCESS.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfCargoExcessRater::validate(const GulfCargoExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double GulfCargoExcessRater::rateCommission(const GulfCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCESS.COMMISSION", 0.95);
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

double GulfCargoExcessRater::rateBrokerageByRoute(const GulfCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCESS.BROKERAGEBYROUTE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoExcessRater::rateSurcharge(const GulfCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCESS.SURCHARGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoExcessRater::rateReserveForTerm(const GulfCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCESS.RESERVEFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoExcessRater::rateBrokerageByAge(const GulfCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCESS.BROKERAGEBYAGE", 1.25);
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

double GulfCargoExcessRater::rateLevyForPeril(const GulfCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCESS.LEVYFORPERIL", 1.10);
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

double GulfCargoExcessRater::rateSurchargeByAge(const GulfCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCESS.SURCHARGEBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoExcessRater::rateSurchargeByClass(const GulfCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCESS.SURCHARGEBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoExcessRater::rateLevyForTerm(const GulfCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_EXCESS.LEVYFORTERM", 1.25);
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

}  // namespace qnm::pricing
