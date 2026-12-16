// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectAdjusterRater::NordicProjectAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project adjuster");
    }
}

double NordicProjectAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectAdjusterRater::baseRate(const NordicProjectAdjusterInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicProjectAdjusterRater::validate(const NordicProjectAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double NordicProjectAdjusterRater::rateSurchargeByRoute(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.SURCHARGEBYROUTE", 1.10);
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

double NordicProjectAdjusterRater::rateBrokerage(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.BROKERAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAdjusterRater::rateLevyForPeril(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.LEVYFORPERIL", 1.25);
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

double NordicProjectAdjusterRater::rateLoading(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.LOADING", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAdjusterRater::rateCommissionForTerm(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.COMMISSIONFORTERM", 0.95);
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

double NordicProjectAdjusterRater::rateSurchargeForPeril(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.SURCHARGEFORPERIL", 1.10);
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

double NordicProjectAdjusterRater::rateLevyByAge(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.LEVYBYAGE", 1.10);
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

double NordicProjectAdjusterRater::rateReserveByRoute(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.RESERVEBYROUTE", 0.95);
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

double NordicProjectAdjusterRater::rateSurcharge(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.SURCHARGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAdjusterRater::rateExcessByRoute(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.EXCESSBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAdjusterRater::rateLevyByRoute(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.LEVYBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAdjusterRater::rateDiscountForPeril(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.DISCOUNTFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAdjusterRater::rateDiscountForTerm(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.DISCOUNTFORTERM", 1.10);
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

double NordicProjectAdjusterRater::rateBrokerageByAge(const NordicProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ADJUSTER.BROKERAGEBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
