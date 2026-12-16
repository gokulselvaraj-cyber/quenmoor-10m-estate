// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullExclusionRater::NordicHullExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull exclusion");
    }
}

double NordicHullExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullExclusionRater::baseRate(const NordicHullExclusionInput& in) const {
    const double rate = lookup("NORDIC_HULL_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicHullExclusionRater::validate(const NordicHullExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicHullExclusionRater::rateLevyByRoute(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.LEVYBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullExclusionRater::rateSurchargeByRoute(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.SURCHARGEBYROUTE", 1.10);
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

double NordicHullExclusionRater::rateExcess(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.EXCESS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullExclusionRater::rateReserveByClass(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.RESERVEBYCLASS", 1.10);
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

double NordicHullExclusionRater::rateLevyForTerm(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.LEVYFORTERM", 1.10);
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

double NordicHullExclusionRater::rateLoadingForTerm(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.LOADINGFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullExclusionRater::rateBrokerageForPeril(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.BROKERAGEFORPERIL", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullExclusionRater::rateDiscountByRoute(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.DISCOUNTBYROUTE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullExclusionRater::rateSurcharge(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.SURCHARGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullExclusionRater::rateCommissionByAge(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.COMMISSIONBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullExclusionRater::rateReserveByRoute(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.RESERVEBYROUTE", 1.00);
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

double NordicHullExclusionRater::rateSurchargeByClass(const NordicHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_EXCLUSION.SURCHARGEBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
