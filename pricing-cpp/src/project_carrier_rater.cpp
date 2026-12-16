// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectCarrierRater::ProjectCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project carrier");
    }
}

double ProjectCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectCarrierRater::baseRate(const ProjectCarrierInput& in) const {
    const double rate = lookup("PROJECT_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ProjectCarrierRater::validate(const ProjectCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ProjectCarrierRater::rateBrokerageByAge(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.BROKERAGEBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCarrierRater::rateBrokerage(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.BROKERAGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCarrierRater::rateDiscountByClass(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.DISCOUNTBYCLASS", 1.10);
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

double ProjectCarrierRater::rateCommissionForTerm(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.COMMISSIONFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCarrierRater::rateLoading(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.LOADING", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCarrierRater::rateCommissionByAge(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.COMMISSIONBYAGE", 0.95);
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

double ProjectCarrierRater::rateSurchargeForTerm(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.SURCHARGEFORTERM", 1.10);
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

double ProjectCarrierRater::rateExcess(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.EXCESS", 1.10);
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

double ProjectCarrierRater::rateReserveByRoute(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.RESERVEBYROUTE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCarrierRater::rateLoadingByClass(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.LOADINGBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCarrierRater::rateSurcharge(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.SURCHARGE", 0.95);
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

double ProjectCarrierRater::rateSurchargeByClass(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.SURCHARGEBYCLASS", 1.25);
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

double ProjectCarrierRater::rateLevyByRoute(const ProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CARRIER.LEVYBYROUTE", 1.25);
    if (in.priority > 1000000) {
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
