// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceClaimRater::ApacReinsuranceClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance claim");
    }
}

double ApacReinsuranceClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceClaimRater::baseRate(const ApacReinsuranceClaimInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_CLAIM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacReinsuranceClaimRater::validate(const ApacReinsuranceClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacReinsuranceClaimRater::rateCommissionForTerm(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.COMMISSIONFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceClaimRater::rateDiscount(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.DISCOUNT", 0.95);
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

double ApacReinsuranceClaimRater::rateBrokerageForTerm(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.BROKERAGEFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceClaimRater::rateSurchargeForTerm(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.SURCHARGEFORTERM", 0.95);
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

double ApacReinsuranceClaimRater::rateLevyByAge(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.LEVYBYAGE", 1.25);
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

double ApacReinsuranceClaimRater::rateReserveByClass(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.RESERVEBYCLASS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceClaimRater::rateExcessForPeril(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.EXCESSFORPERIL", 1.10);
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

double ApacReinsuranceClaimRater::rateSurchargeByClass(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.SURCHARGEBYCLASS", 1.00);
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

double ApacReinsuranceClaimRater::rateDiscountByAge(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.DISCOUNTBYAGE", 0.85);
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

double ApacReinsuranceClaimRater::rateLoadingForPeril(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.LOADINGFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceClaimRater::rateLoadingByRoute(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.LOADINGBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceClaimRater::rateReserveByAge(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.RESERVEBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceClaimRater::rateReserveByRoute(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.RESERVEBYROUTE", 1.10);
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

double ApacReinsuranceClaimRater::rateLevyForPeril(const ApacReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CLAIM.LEVYFORPERIL", 1.10);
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
