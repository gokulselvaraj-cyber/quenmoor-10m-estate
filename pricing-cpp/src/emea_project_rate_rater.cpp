// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectRateRater::EmeaProjectRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project rate");
    }
}

double EmeaProjectRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectRateRater::baseRate(const EmeaProjectRateInput& in) const {
    const double rate = lookup("EMEA_PROJECT_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaProjectRateRater::validate(const EmeaProjectRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaProjectRateRater::rateSurchargeForTerm(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.SURCHARGEFORTERM", 0.95);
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

double EmeaProjectRateRater::rateDiscountForTerm(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.DISCOUNTFORTERM", 1.25);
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

double EmeaProjectRateRater::rateLevyByRoute(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.LEVYBYROUTE", 1.25);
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

double EmeaProjectRateRater::rateBrokerageByClass(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.BROKERAGEBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRateRater::rateLevyForTerm(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.LEVYFORTERM", 1.25);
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

double EmeaProjectRateRater::rateLevyByClass(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.LEVYBYCLASS", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRateRater::rateSurchargeByRoute(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.SURCHARGEBYROUTE", 1.10);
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

double EmeaProjectRateRater::rateExcessByRoute(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.EXCESSBYROUTE", 0.95);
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

double EmeaProjectRateRater::rateLevy(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.LEVY", 0.85);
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

double EmeaProjectRateRater::rateLevyForPeril(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.LEVYFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRateRater::rateSurchargeByClass(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.SURCHARGEBYCLASS", 1.10);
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

double EmeaProjectRateRater::rateReserveByAge(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.RESERVEBYAGE", 1.25);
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

double EmeaProjectRateRater::rateExcess(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.EXCESS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRateRater::rateLoadingForTerm(const EmeaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RATE.LOADINGFORTERM", 1.00);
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

}  // namespace qnm::pricing
