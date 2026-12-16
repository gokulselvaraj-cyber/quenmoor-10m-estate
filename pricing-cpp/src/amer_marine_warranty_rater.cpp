// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineWarrantyRater::AmerMarineWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine warranty");
    }
}

double AmerMarineWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineWarrantyRater::baseRate(const AmerMarineWarrantyInput& in) const {
    const double rate = lookup("AMER_MARINE_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerMarineWarrantyRater::validate(const AmerMarineWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerMarineWarrantyRater::rateBrokerageForTerm(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.BROKERAGEFORTERM", 1.25);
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

double AmerMarineWarrantyRater::rateExcess(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.EXCESS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineWarrantyRater::rateCommissionByAge(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.COMMISSIONBYAGE", 1.25);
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

double AmerMarineWarrantyRater::rateReserveByAge(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.RESERVEBYAGE", 1.10);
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

double AmerMarineWarrantyRater::rateLevyByAge(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.LEVYBYAGE", 1.25);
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

double AmerMarineWarrantyRater::rateBrokerageByClass(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.BROKERAGEBYCLASS", 1.10);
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

double AmerMarineWarrantyRater::rateCommissionByClass(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.COMMISSIONBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineWarrantyRater::rateDiscountForTerm(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.DISCOUNTFORTERM", 0.85);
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

double AmerMarineWarrantyRater::rateLevyForPeril(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.LEVYFORPERIL", 0.95);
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

double AmerMarineWarrantyRater::rateExcessForPeril(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.EXCESSFORPERIL", 1.00);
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

double AmerMarineWarrantyRater::rateReserveForPeril(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.RESERVEFORPERIL", 1.10);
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

double AmerMarineWarrantyRater::rateCommissionByRoute(const AmerMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_WARRANTY.COMMISSIONBYROUTE", 1.10);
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

}  // namespace qnm::pricing
