// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandCancellationRater::ApacInlandCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland cancellation");
    }
}

double ApacInlandCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandCancellationRater::baseRate(const ApacInlandCancellationInput& in) const {
    const double rate = lookup("APAC_INLAND_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacInlandCancellationRater::validate(const ApacInlandCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacInlandCancellationRater::rateLevyForTerm(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.LEVYFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCancellationRater::rateSurchargeByClass(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.SURCHARGEBYCLASS", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCancellationRater::rateBrokerageByAge(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.BROKERAGEBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCancellationRater::rateBrokerage(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.BROKERAGE", 1.25);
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

double ApacInlandCancellationRater::rateCommissionForPeril(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.COMMISSIONFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCancellationRater::rateReserveByAge(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.RESERVEBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCancellationRater::rateCommissionForTerm(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.COMMISSIONFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCancellationRater::rateCommissionByAge(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.COMMISSIONBYAGE", 1.00);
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

double ApacInlandCancellationRater::rateBrokerageForPeril(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCancellationRater::rateDiscountForTerm(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.DISCOUNTFORTERM", 1.10);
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

double ApacInlandCancellationRater::rateSurchargeForPeril(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.SURCHARGEFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCancellationRater::rateDiscountForPeril(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.DISCOUNTFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCancellationRater::rateLevyForPeril(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.LEVYFORPERIL", 1.25);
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

double ApacInlandCancellationRater::rateLoading(const ApacInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CANCELLATION.LOADING", 1.10);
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

}  // namespace qnm::pricing
