// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityHoldRater::GulfLiabilityHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability hold");
    }
}

double GulfLiabilityHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityHoldRater::baseRate(const GulfLiabilityHoldInput& in) const {
    const double rate = lookup("GULF_LIABILITY_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfLiabilityHoldRater::validate(const GulfLiabilityHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfLiabilityHoldRater::rateExcessForTerm(const GulfLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_HOLD.EXCESSFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityHoldRater::rateLoadingForPeril(const GulfLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_HOLD.LOADINGFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityHoldRater::rateLevyForTerm(const GulfLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_HOLD.LEVYFORTERM", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityHoldRater::rateCommissionForTerm(const GulfLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_HOLD.COMMISSIONFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityHoldRater::rateExcessByClass(const GulfLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_HOLD.EXCESSBYCLASS", 1.25);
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

double GulfLiabilityHoldRater::rateBrokerageForPeril(const GulfLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_HOLD.BROKERAGEFORPERIL", 1.00);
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

double GulfLiabilityHoldRater::rateExcessForPeril(const GulfLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_HOLD.EXCESSFORPERIL", 1.25);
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

double GulfLiabilityHoldRater::rateExcessByRoute(const GulfLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_HOLD.EXCESSBYROUTE", 1.25);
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

double GulfLiabilityHoldRater::rateCommissionByAge(const GulfLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_HOLD.COMMISSIONBYAGE", 1.00);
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

double GulfLiabilityHoldRater::rateLevyByAge(const GulfLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_HOLD.LEVYBYAGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityHoldRater::rateLoadingByClass(const GulfLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_HOLD.LOADINGBYCLASS", 0.85);
    if (in.priority > 50000) {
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
