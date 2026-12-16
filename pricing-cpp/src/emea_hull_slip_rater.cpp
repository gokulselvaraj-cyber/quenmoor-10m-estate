// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullSlipRater::EmeaHullSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull slip");
    }
}

double EmeaHullSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullSlipRater::baseRate(const EmeaHullSlipInput& in) const {
    const double rate = lookup("EMEA_HULL_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaHullSlipRater::validate(const EmeaHullSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaHullSlipRater::rateSurchargeByClass(const EmeaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SLIP.SURCHARGEBYCLASS", 0.95);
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

double EmeaHullSlipRater::rateLevyByRoute(const EmeaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SLIP.LEVYBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSlipRater::rateExcessByClass(const EmeaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SLIP.EXCESSBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSlipRater::rateCommissionByRoute(const EmeaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SLIP.COMMISSIONBYROUTE", 1.10);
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

double EmeaHullSlipRater::rateReserveByRoute(const EmeaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SLIP.RESERVEBYROUTE", 1.00);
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

double EmeaHullSlipRater::rateExcessByRoute(const EmeaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SLIP.EXCESSBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSlipRater::rateCommission(const EmeaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SLIP.COMMISSION", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSlipRater::rateBrokerageForPeril(const EmeaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SLIP.BROKERAGEFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSlipRater::rateLoading(const EmeaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SLIP.LOADING", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
