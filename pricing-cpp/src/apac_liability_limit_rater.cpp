// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityLimitRater::ApacLiabilityLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability limit");
    }
}

double ApacLiabilityLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityLimitRater::baseRate(const ApacLiabilityLimitInput& in) const {
    const double rate = lookup("APAC_LIABILITY_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> ApacLiabilityLimitRater::validate(const ApacLiabilityLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacLiabilityLimitRater::rateCommissionByRoute(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.COMMISSIONBYROUTE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateDiscount(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.DISCOUNT", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateBrokerageForPeril(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.BROKERAGEFORPERIL", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateLevyByRoute(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.LEVYBYROUTE", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateCommission(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.COMMISSION", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateLoadingByRoute(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.LOADINGBYROUTE", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateExcessByAge(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.EXCESSBYAGE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateReserve(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.RESERVE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateReserveForPeril(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.RESERVEFORPERIL", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateExcessByClass(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.EXCESSBYCLASS", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateLevyByClass(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.LEVYBYCLASS", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateDiscountForTerm(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.DISCOUNTFORTERM", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateDiscountByAge(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.DISCOUNTBYAGE", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLimitRater::rateLoadingByAge(const ApacLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LIMIT.LOADINGBYAGE", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
