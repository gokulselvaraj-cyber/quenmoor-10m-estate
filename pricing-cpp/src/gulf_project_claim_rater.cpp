// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectClaimRater::GulfProjectClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project claim");
    }
}

double GulfProjectClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectClaimRater::baseRate(const GulfProjectClaimInput& in) const {
    const double rate = lookup("GULF_PROJECT_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfProjectClaimRater::validate(const GulfProjectClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfProjectClaimRater::rateExcessByClass(const GulfProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CLAIM.EXCESSBYCLASS", 1.25);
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

double GulfProjectClaimRater::rateDiscountForTerm(const GulfProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CLAIM.DISCOUNTFORTERM", 0.95);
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

double GulfProjectClaimRater::rateLevyByClass(const GulfProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CLAIM.LEVYBYCLASS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectClaimRater::rateLevyByRoute(const GulfProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CLAIM.LEVYBYROUTE", 0.95);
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

double GulfProjectClaimRater::rateBrokerageByClass(const GulfProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CLAIM.BROKERAGEBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectClaimRater::rateLevyByAge(const GulfProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CLAIM.LEVYBYAGE", 1.10);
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

double GulfProjectClaimRater::rateCommission(const GulfProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CLAIM.COMMISSION", 1.10);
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

double GulfProjectClaimRater::rateSurchargeForPeril(const GulfProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CLAIM.SURCHARGEFORPERIL", 0.85);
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

double GulfProjectClaimRater::rateReserveByClass(const GulfProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_CLAIM.RESERVEBYCLASS", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
