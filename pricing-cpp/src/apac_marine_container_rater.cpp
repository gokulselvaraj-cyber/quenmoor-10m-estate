// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineContainerRater::ApacMarineContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine container");
    }
}

double ApacMarineContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineContainerRater::baseRate(const ApacMarineContainerInput& in) const {
    const double rate = lookup("APAC_MARINE_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacMarineContainerRater::validate(const ApacMarineContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacMarineContainerRater::rateReserveForPeril(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.RESERVEFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineContainerRater::rateSurchargeForPeril(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.SURCHARGEFORPERIL", 1.10);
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

double ApacMarineContainerRater::rateSurchargeByAge(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.SURCHARGEBYAGE", 0.95);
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

double ApacMarineContainerRater::rateLevy(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.LEVY", 1.10);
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

double ApacMarineContainerRater::rateCommissionForPeril(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.COMMISSIONFORPERIL", 0.85);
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

double ApacMarineContainerRater::rateBrokerageForTerm(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.BROKERAGEFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineContainerRater::rateCommissionByClass(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.COMMISSIONBYCLASS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineContainerRater::rateExcessByRoute(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.EXCESSBYROUTE", 1.00);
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

double ApacMarineContainerRater::rateLevyForPeril(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.LEVYFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineContainerRater::rateCommissionByAge(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.COMMISSIONBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineContainerRater::rateBrokerageByClass(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.BROKERAGEBYCLASS", 0.95);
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

double ApacMarineContainerRater::rateDiscountByAge(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.DISCOUNTBYAGE", 1.00);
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

double ApacMarineContainerRater::rateExcessForPeril(const ApacMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CONTAINER.EXCESSFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
