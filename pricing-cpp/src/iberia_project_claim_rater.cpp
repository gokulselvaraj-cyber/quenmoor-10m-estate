// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectClaimRater::IberiaProjectClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project claim");
    }
}

double IberiaProjectClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectClaimRater::baseRate(const IberiaProjectClaimInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaProjectClaimRater::validate(const IberiaProjectClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaProjectClaimRater::rateBrokerageForTerm(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.BROKERAGEFORTERM", 1.10);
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

double IberiaProjectClaimRater::rateLevyByRoute(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.LEVYBYROUTE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectClaimRater::rateExcessByAge(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectClaimRater::rateCommission(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.COMMISSION", 1.25);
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

double IberiaProjectClaimRater::rateReserveForTerm(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.RESERVEFORTERM", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectClaimRater::rateDiscount(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.DISCOUNT", 1.10);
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

double IberiaProjectClaimRater::rateReserveByAge(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.RESERVEBYAGE", 1.25);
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

double IberiaProjectClaimRater::rateSurchargeByRoute(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.SURCHARGEBYROUTE", 1.10);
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

double IberiaProjectClaimRater::rateExcessByClass(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.EXCESSBYCLASS", 0.85);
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

double IberiaProjectClaimRater::rateLoadingByAge(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.LOADINGBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectClaimRater::rateReserveForPeril(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.RESERVEFORPERIL", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectClaimRater::rateLoadingForTerm(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.LOADINGFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectClaimRater::rateLevyByClass(const IberiaProjectClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CLAIM.LEVYBYCLASS", 0.95);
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

}  // namespace qnm::pricing
