// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectCessionRater::NordicProjectCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project cession");
    }
}

double NordicProjectCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectCessionRater::baseRate(const NordicProjectCessionInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicProjectCessionRater::validate(const NordicProjectCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicProjectCessionRater::rateBrokerageForPeril(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.BROKERAGEFORPERIL", 1.10);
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

double NordicProjectCessionRater::rateExcess(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.EXCESS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCessionRater::rateDiscountByClass(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.DISCOUNTBYCLASS", 0.95);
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

double NordicProjectCessionRater::rateLevyForTerm(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.LEVYFORTERM", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCessionRater::rateReserveByAge(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.RESERVEBYAGE", 1.25);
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

double NordicProjectCessionRater::rateSurcharge(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.SURCHARGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCessionRater::rateCommissionForPeril(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.COMMISSIONFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCessionRater::rateBrokerageForTerm(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.BROKERAGEFORTERM", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCessionRater::rateSurchargeByClass(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.SURCHARGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCessionRater::rateBrokerageByAge(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.BROKERAGEBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCessionRater::rateDiscountByRoute(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCessionRater::rateExcessForPeril(const NordicProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_CESSION.EXCESSFORPERIL", 1.10);
    if (in.net_amount > 25000000) {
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
