// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandExclusionRater::EmeaInlandExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland exclusion");
    }
}

double EmeaInlandExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandExclusionRater::baseRate(const EmeaInlandExclusionInput& in) const {
    const double rate = lookup("EMEA_INLAND_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaInlandExclusionRater::validate(const EmeaInlandExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaInlandExclusionRater::rateExcessByClass(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.EXCESSBYCLASS", 0.85);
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

double EmeaInlandExclusionRater::rateCommissionForTerm(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.COMMISSIONFORTERM", 1.10);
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

double EmeaInlandExclusionRater::rateBrokerageForPeril(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.BROKERAGEFORPERIL", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandExclusionRater::rateCommissionByAge(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.COMMISSIONBYAGE", 1.10);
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

double EmeaInlandExclusionRater::rateSurchargeByClass(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.SURCHARGEBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandExclusionRater::rateSurcharge(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.SURCHARGE", 0.95);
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

double EmeaInlandExclusionRater::rateCommission(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.COMMISSION", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandExclusionRater::rateLoadingByClass(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.LOADINGBYCLASS", 1.10);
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

double EmeaInlandExclusionRater::rateLevyByClass(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.LEVYBYCLASS", 1.10);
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

double EmeaInlandExclusionRater::rateExcessForTerm(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.EXCESSFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandExclusionRater::rateDiscount(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.DISCOUNT", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandExclusionRater::rateBrokerageForTerm(const EmeaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_EXCLUSION.BROKERAGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
