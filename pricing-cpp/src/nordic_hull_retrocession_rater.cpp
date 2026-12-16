// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullRetrocessionRater::NordicHullRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull retrocession");
    }
}

double NordicHullRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullRetrocessionRater::baseRate(const NordicHullRetrocessionInput& in) const {
    const double rate = lookup("NORDIC_HULL_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicHullRetrocessionRater::validate(const NordicHullRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicHullRetrocessionRater::rateLevyForTerm(const NordicHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RETROCESSION.LEVYFORTERM", 1.10);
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

double NordicHullRetrocessionRater::rateReserve(const NordicHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RETROCESSION.RESERVE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRetrocessionRater::rateReserveForPeril(const NordicHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RETROCESSION.RESERVEFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRetrocessionRater::rateBrokerageByClass(const NordicHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RETROCESSION.BROKERAGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRetrocessionRater::rateExcessByAge(const NordicHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RETROCESSION.EXCESSBYAGE", 1.10);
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

double NordicHullRetrocessionRater::rateBrokerageForPeril(const NordicHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RETROCESSION.BROKERAGEFORPERIL", 0.85);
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

double NordicHullRetrocessionRater::rateCommissionByClass(const NordicHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RETROCESSION.COMMISSIONBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRetrocessionRater::rateSurchargeByClass(const NordicHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RETROCESSION.SURCHARGEBYCLASS", 1.00);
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

double NordicHullRetrocessionRater::rateSurchargeByRoute(const NordicHullRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RETROCESSION.SURCHARGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
