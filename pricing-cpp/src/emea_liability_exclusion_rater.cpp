// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityExclusionRater::EmeaLiabilityExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability exclusion");
    }
}

double EmeaLiabilityExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityExclusionRater::baseRate(const EmeaLiabilityExclusionInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityExclusionRater::validate(const EmeaLiabilityExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaLiabilityExclusionRater::rateExcessByRoute(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.EXCESSBYROUTE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityExclusionRater::rateExcessForTerm(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.EXCESSFORTERM", 0.95);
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

double EmeaLiabilityExclusionRater::rateReserveForTerm(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.RESERVEFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityExclusionRater::rateLevyForTerm(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.LEVYFORTERM", 1.25);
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

double EmeaLiabilityExclusionRater::rateReserveByClass(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.RESERVEBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityExclusionRater::rateBrokerageByAge(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.BROKERAGEBYAGE", 0.95);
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

double EmeaLiabilityExclusionRater::rateBrokerage(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.BROKERAGE", 1.00);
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

double EmeaLiabilityExclusionRater::rateLoadingForTerm(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.LOADINGFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityExclusionRater::rateBrokerageForPeril(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.BROKERAGEFORPERIL", 0.85);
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

double EmeaLiabilityExclusionRater::rateSurchargeByClass(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.SURCHARGEBYCLASS", 0.95);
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

double EmeaLiabilityExclusionRater::rateDiscount(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.DISCOUNT", 0.95);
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

double EmeaLiabilityExclusionRater::rateBrokerageByRoute(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.BROKERAGEBYROUTE", 0.95);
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

double EmeaLiabilityExclusionRater::rateLoading(const EmeaLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXCLUSION.LOADING", 1.10);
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

}  // namespace qnm::pricing
