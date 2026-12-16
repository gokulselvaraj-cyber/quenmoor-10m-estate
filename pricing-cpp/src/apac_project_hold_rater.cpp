// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectHoldRater::ApacProjectHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project hold");
    }
}

double ApacProjectHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectHoldRater::baseRate(const ApacProjectHoldInput& in) const {
    const double rate = lookup("APAC_PROJECT_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacProjectHoldRater::validate(const ApacProjectHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacProjectHoldRater::rateReserveForTerm(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.RESERVEFORTERM", 0.95);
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

double ApacProjectHoldRater::rateBrokerageByRoute(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.BROKERAGEBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectHoldRater::rateLevyForPeril(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.LEVYFORPERIL", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectHoldRater::rateBrokerageForPeril(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.BROKERAGEFORPERIL", 1.10);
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

double ApacProjectHoldRater::rateLoadingByRoute(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.LOADINGBYROUTE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectHoldRater::rateExcessByClass(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.EXCESSBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectHoldRater::rateLevyForTerm(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.LEVYFORTERM", 0.95);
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

double ApacProjectHoldRater::rateCommissionForTerm(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.COMMISSIONFORTERM", 1.00);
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

double ApacProjectHoldRater::rateDiscountForPeril(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectHoldRater::rateLoadingForPeril(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.LOADINGFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectHoldRater::rateSurcharge(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.SURCHARGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectHoldRater::rateSurchargeForPeril(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.SURCHARGEFORPERIL", 1.10);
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

double ApacProjectHoldRater::rateExcess(const ApacProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_HOLD.EXCESS", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
