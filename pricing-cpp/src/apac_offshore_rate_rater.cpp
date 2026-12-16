// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreRateRater::ApacOffshoreRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore rate");
    }
}

double ApacOffshoreRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreRateRater::baseRate(const ApacOffshoreRateInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_RATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacOffshoreRateRater::validate(const ApacOffshoreRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacOffshoreRateRater::rateDiscountForTerm(const ApacOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RATE.DISCOUNTFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRateRater::rateCommissionForTerm(const ApacOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RATE.COMMISSIONFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRateRater::rateSurchargeForPeril(const ApacOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RATE.SURCHARGEFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRateRater::rateSurcharge(const ApacOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RATE.SURCHARGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRateRater::rateBrokerage(const ApacOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RATE.BROKERAGE", 0.85);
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

double ApacOffshoreRateRater::rateExcessByAge(const ApacOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RATE.EXCESSBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRateRater::rateReserve(const ApacOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RATE.RESERVE", 0.85);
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

double ApacOffshoreRateRater::rateLoadingForTerm(const ApacOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RATE.LOADINGFORTERM", 1.25);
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

double ApacOffshoreRateRater::rateCommission(const ApacOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RATE.COMMISSION", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRateRater::rateLoadingForPeril(const ApacOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RATE.LOADINGFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRateRater::rateExcessForTerm(const ApacOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RATE.EXCESSFORTERM", 1.10);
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
