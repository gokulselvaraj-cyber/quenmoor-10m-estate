// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityExcessRater::ApacLiabilityExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability excess");
    }
}

double ApacLiabilityExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityExcessRater::baseRate(const ApacLiabilityExcessInput& in) const {
    const double rate = lookup("APAC_LIABILITY_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacLiabilityExcessRater::validate(const ApacLiabilityExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacLiabilityExcessRater::rateExcessByAge(const ApacLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCESS.EXCESSBYAGE", 1.25);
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

double ApacLiabilityExcessRater::rateReserveByRoute(const ApacLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCESS.RESERVEBYROUTE", 1.25);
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

double ApacLiabilityExcessRater::rateLevyForTerm(const ApacLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCESS.LEVYFORTERM", 0.95);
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

double ApacLiabilityExcessRater::rateDiscountByAge(const ApacLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCESS.DISCOUNTBYAGE", 0.85);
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

double ApacLiabilityExcessRater::rateLevyByRoute(const ApacLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCESS.LEVYBYROUTE", 0.95);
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

double ApacLiabilityExcessRater::rateExcessForTerm(const ApacLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCESS.EXCESSFORTERM", 1.00);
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

double ApacLiabilityExcessRater::rateLoadingByAge(const ApacLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCESS.LOADINGBYAGE", 0.95);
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

double ApacLiabilityExcessRater::rateBrokerageByClass(const ApacLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCESS.BROKERAGEBYCLASS", 1.25);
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

double ApacLiabilityExcessRater::rateDiscountForTerm(const ApacLiabilityExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXCESS.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
