// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceExclusionRater::EmeaReinsuranceExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance exclusion");
    }
}

double EmeaReinsuranceExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceExclusionRater::baseRate(const EmeaReinsuranceExclusionInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceExclusionRater::validate(const EmeaReinsuranceExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaReinsuranceExclusionRater::rateBrokerageByClass(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.BROKERAGEBYCLASS", 1.00);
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

double EmeaReinsuranceExclusionRater::rateDiscountByRoute(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.DISCOUNTBYROUTE", 1.10);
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

double EmeaReinsuranceExclusionRater::rateDiscountForPeril(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.DISCOUNTFORPERIL", 1.00);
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

double EmeaReinsuranceExclusionRater::rateReserveForPeril(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.RESERVEFORPERIL", 0.85);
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

double EmeaReinsuranceExclusionRater::rateDiscount(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.DISCOUNT", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceExclusionRater::rateLevyByRoute(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.LEVYBYROUTE", 0.85);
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

double EmeaReinsuranceExclusionRater::rateCommission(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.COMMISSION", 1.00);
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

double EmeaReinsuranceExclusionRater::rateCommissionForPeril(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.COMMISSIONFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceExclusionRater::rateLevyForPeril(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.LEVYFORPERIL", 1.00);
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

double EmeaReinsuranceExclusionRater::rateSurcharge(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.SURCHARGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceExclusionRater::rateSurchargeByRoute(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.SURCHARGEBYROUTE", 0.95);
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

double EmeaReinsuranceExclusionRater::rateLoadingForTerm(const EmeaReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCLUSION.LOADINGFORTERM", 0.85);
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

}  // namespace qnm::pricing
