// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectAccumulationRater::ApacProjectAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project accumulation");
    }
}

double ApacProjectAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectAccumulationRater::baseRate(const ApacProjectAccumulationInput& in) const {
    const double rate = lookup("APAC_PROJECT_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacProjectAccumulationRater::validate(const ApacProjectAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacProjectAccumulationRater::rateReserveForTerm(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.RESERVEFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAccumulationRater::rateLevyForPeril(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.LEVYFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAccumulationRater::rateExcess(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.EXCESS", 1.10);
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

double ApacProjectAccumulationRater::rateReserve(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.RESERVE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAccumulationRater::rateCommissionForTerm(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.COMMISSIONFORTERM", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAccumulationRater::rateExcessByAge(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.EXCESSBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAccumulationRater::rateCommissionForPeril(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.COMMISSIONFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAccumulationRater::rateSurchargeForTerm(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.SURCHARGEFORTERM", 1.10);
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

double ApacProjectAccumulationRater::rateExcessByRoute(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.EXCESSBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAccumulationRater::rateLoadingForPeril(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.LOADINGFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAccumulationRater::rateLevyForTerm(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.LEVYFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAccumulationRater::rateBrokerageByAge(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.BROKERAGEBYAGE", 0.85);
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

double ApacProjectAccumulationRater::rateLevyByClass(const ApacProjectAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_ACCUMULATION.LEVYBYCLASS", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
