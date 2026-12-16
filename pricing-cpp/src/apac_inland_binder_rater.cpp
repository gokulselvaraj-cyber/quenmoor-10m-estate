// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandBinderRater::ApacInlandBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland binder");
    }
}

double ApacInlandBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandBinderRater::baseRate(const ApacInlandBinderInput& in) const {
    const double rate = lookup("APAC_INLAND_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacInlandBinderRater::validate(const ApacInlandBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacInlandBinderRater::rateBrokerageByAge(const ApacInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BINDER.BROKERAGEBYAGE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandBinderRater::rateCommissionByAge(const ApacInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BINDER.COMMISSIONBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandBinderRater::rateLoadingForPeril(const ApacInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BINDER.LOADINGFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandBinderRater::rateDiscountForPeril(const ApacInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BINDER.DISCOUNTFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandBinderRater::rateBrokerageForTerm(const ApacInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BINDER.BROKERAGEFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandBinderRater::rateLevyForTerm(const ApacInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BINDER.LEVYFORTERM", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandBinderRater::rateBrokerageForPeril(const ApacInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BINDER.BROKERAGEFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandBinderRater::rateExcessByAge(const ApacInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BINDER.EXCESSBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandBinderRater::rateCommissionForPeril(const ApacInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BINDER.COMMISSIONFORPERIL", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandBinderRater::rateSurchargeForTerm(const ApacInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BINDER.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
