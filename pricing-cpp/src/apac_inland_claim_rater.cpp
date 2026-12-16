// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandClaimRater::ApacInlandClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland claim");
    }
}

double ApacInlandClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandClaimRater::baseRate(const ApacInlandClaimInput& in) const {
    const double rate = lookup("APAC_INLAND_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacInlandClaimRater::validate(const ApacInlandClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacInlandClaimRater::rateBrokerageForPeril(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.BROKERAGEFORPERIL", 0.85);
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

double ApacInlandClaimRater::rateExcessForTerm(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.EXCESSFORTERM", 0.95);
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

double ApacInlandClaimRater::rateDiscountForPeril(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.DISCOUNTFORPERIL", 1.00);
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

double ApacInlandClaimRater::rateLoadingForTerm(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.LOADINGFORTERM", 1.25);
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

double ApacInlandClaimRater::rateBrokerageByClass(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.BROKERAGEBYCLASS", 0.95);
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

double ApacInlandClaimRater::rateReserve(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.RESERVE", 1.25);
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

double ApacInlandClaimRater::rateDiscount(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.DISCOUNT", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandClaimRater::rateLevyByAge(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.LEVYBYAGE", 1.25);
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

double ApacInlandClaimRater::rateLevyByRoute(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.LEVYBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandClaimRater::rateLoadingForPeril(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.LOADINGFORPERIL", 0.85);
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

double ApacInlandClaimRater::rateLoadingByRoute(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.LOADINGBYROUTE", 0.85);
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

double ApacInlandClaimRater::rateSurchargeForTerm(const ApacInlandClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CLAIM.SURCHARGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
