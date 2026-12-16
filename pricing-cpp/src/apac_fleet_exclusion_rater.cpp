// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetExclusionRater::ApacFleetExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet exclusion");
    }
}

double ApacFleetExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetExclusionRater::baseRate(const ApacFleetExclusionInput& in) const {
    const double rate = lookup("APAC_FLEET_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacFleetExclusionRater::validate(const ApacFleetExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacFleetExclusionRater::rateCommission(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.COMMISSION", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExclusionRater::rateExcessByRoute(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.EXCESSBYROUTE", 0.95);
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

double ApacFleetExclusionRater::rateReserveForTerm(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.RESERVEFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExclusionRater::rateCommissionByRoute(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.COMMISSIONBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExclusionRater::rateLevyByClass(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.LEVYBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExclusionRater::rateSurcharge(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.SURCHARGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExclusionRater::rateDiscount(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.DISCOUNT", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExclusionRater::rateDiscountByRoute(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.DISCOUNTBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExclusionRater::rateReserveByAge(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.RESERVEBYAGE", 0.85);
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

double ApacFleetExclusionRater::rateLoadingForTerm(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.LOADINGFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExclusionRater::rateDiscountByAge(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.DISCOUNTBYAGE", 0.95);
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

double ApacFleetExclusionRater::rateSurchargeByRoute(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.SURCHARGEBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExclusionRater::rateReserveForPeril(const ApacFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCLUSION.RESERVEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
