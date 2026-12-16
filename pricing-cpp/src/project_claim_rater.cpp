// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectClaimRater::ProjectClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project claim");
    }
}

double ProjectClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectClaimRater::baseRate(const ProjectClaimInput& in) const {
    const double rate = lookup("PROJECT_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ProjectClaimRater::validate(const ProjectClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ProjectClaimRater::rateBrokerageByAge(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.BROKERAGEBYAGE", 0.95);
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

double ProjectClaimRater::rateExcessByRoute(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.EXCESSBYROUTE", 1.00);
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

double ProjectClaimRater::rateCommission(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.COMMISSION", 1.25);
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

double ProjectClaimRater::rateDiscountByRoute(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.DISCOUNTBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectClaimRater::rateExcessForTerm(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.EXCESSFORTERM", 1.25);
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

double ProjectClaimRater::rateLoadingForTerm(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.LOADINGFORTERM", 1.10);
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

double ProjectClaimRater::rateLevyByAge(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.LEVYBYAGE", 1.10);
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

double ProjectClaimRater::rateDiscountForPeril(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.DISCOUNTFORPERIL", 0.85);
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

double ProjectClaimRater::rateLevyByClass(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.LEVYBYCLASS", 1.10);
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

double ProjectClaimRater::rateReserveByRoute(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.RESERVEBYROUTE", 1.10);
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

double ProjectClaimRater::rateSurchargeByClass(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.SURCHARGEBYCLASS", 1.25);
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

double ProjectClaimRater::rateSurchargeForPeril(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.SURCHARGEFORPERIL", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectClaimRater::rateLoadingByClass(const ProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CLAIM.LOADINGBYCLASS", 0.95);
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

}  // namespace qnm::pricing
