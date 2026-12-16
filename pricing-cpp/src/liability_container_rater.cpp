// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityContainerRater::LiabilityContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability container");
    }
}

double LiabilityContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityContainerRater::baseRate(const LiabilityContainerInput& in) const {
    const double rate = lookup("LIABILITY_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> LiabilityContainerRater::validate(const LiabilityContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double LiabilityContainerRater::rateCommissionByAge(const LiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONTAINER.COMMISSIONBYAGE", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityContainerRater::rateCommissionForTerm(const LiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONTAINER.COMMISSIONFORTERM", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityContainerRater::rateDiscountByAge(const LiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONTAINER.DISCOUNTBYAGE", 0.95);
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

double LiabilityContainerRater::rateLevyByAge(const LiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONTAINER.LEVYBYAGE", 1.10);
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

double LiabilityContainerRater::rateLoadingByRoute(const LiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONTAINER.LOADINGBYROUTE", 1.10);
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

double LiabilityContainerRater::rateLoadingByAge(const LiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONTAINER.LOADINGBYAGE", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityContainerRater::rateBrokerageForPeril(const LiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONTAINER.BROKERAGEFORPERIL", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityContainerRater::rateLevyForTerm(const LiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONTAINER.LEVYFORTERM", 0.85);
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

double LiabilityContainerRater::rateLoading(const LiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONTAINER.LOADING", 1.25);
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

double LiabilityContainerRater::rateExcessForPeril(const LiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CONTAINER.EXCESSFORPERIL", 0.95);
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

}  // namespace qnm::pricing
