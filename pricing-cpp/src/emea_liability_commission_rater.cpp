// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityCommissionRater::EmeaLiabilityCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability commission");
    }
}

double EmeaLiabilityCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityCommissionRater::baseRate(const EmeaLiabilityCommissionInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityCommissionRater::validate(const EmeaLiabilityCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaLiabilityCommissionRater::rateSurcharge(const EmeaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COMMISSION.SURCHARGE", 1.10);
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

double EmeaLiabilityCommissionRater::rateSurchargeByAge(const EmeaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COMMISSION.SURCHARGEBYAGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCommissionRater::rateBrokerageForTerm(const EmeaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COMMISSION.BROKERAGEFORTERM", 1.00);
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

double EmeaLiabilityCommissionRater::rateExcessByClass(const EmeaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COMMISSION.EXCESSBYCLASS", 0.85);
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

double EmeaLiabilityCommissionRater::rateReserve(const EmeaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COMMISSION.RESERVE", 0.95);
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

double EmeaLiabilityCommissionRater::rateLevyByRoute(const EmeaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COMMISSION.LEVYBYROUTE", 1.25);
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

double EmeaLiabilityCommissionRater::rateLoadingByAge(const EmeaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COMMISSION.LOADINGBYAGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCommissionRater::rateDiscount(const EmeaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COMMISSION.DISCOUNT", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCommissionRater::rateDiscountForTerm(const EmeaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COMMISSION.DISCOUNTFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
