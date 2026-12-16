// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityClaimRater::ApacLiabilityClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability claim");
    }
}

double ApacLiabilityClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityClaimRater::baseRate(const ApacLiabilityClaimInput& in) const {
    const double rate = lookup("APAC_LIABILITY_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacLiabilityClaimRater::validate(const ApacLiabilityClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacLiabilityClaimRater::rateDiscountByAge(const ApacLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAIM.DISCOUNTBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityClaimRater::rateExcessForPeril(const ApacLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAIM.EXCESSFORPERIL", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityClaimRater::rateBrokerageByAge(const ApacLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAIM.BROKERAGEBYAGE", 1.10);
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

double ApacLiabilityClaimRater::rateLevy(const ApacLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAIM.LEVY", 1.25);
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

double ApacLiabilityClaimRater::rateReserveByRoute(const ApacLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAIM.RESERVEBYROUTE", 1.10);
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

double ApacLiabilityClaimRater::rateDiscountByRoute(const ApacLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAIM.DISCOUNTBYROUTE", 0.85);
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

double ApacLiabilityClaimRater::rateSurchargeByRoute(const ApacLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAIM.SURCHARGEBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityClaimRater::rateLevyForPeril(const ApacLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAIM.LEVYFORPERIL", 0.85);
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

double ApacLiabilityClaimRater::rateSurchargeByAge(const ApacLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAIM.SURCHARGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
