// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectTreatyRater::ProjectTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project treaty");
    }
}

double ProjectTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectTreatyRater::baseRate(const ProjectTreatyInput& in) const {
    const double rate = lookup("PROJECT_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ProjectTreatyRater::validate(const ProjectTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ProjectTreatyRater::rateExcessByClass(const ProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TREATY.EXCESSBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectTreatyRater::rateDiscountByAge(const ProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TREATY.DISCOUNTBYAGE", 0.95);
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

double ProjectTreatyRater::rateSurchargeByClass(const ProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TREATY.SURCHARGEBYCLASS", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectTreatyRater::rateExcess(const ProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TREATY.EXCESS", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectTreatyRater::rateBrokerageByRoute(const ProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TREATY.BROKERAGEBYROUTE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectTreatyRater::rateSurchargeByRoute(const ProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_TREATY.SURCHARGEBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
