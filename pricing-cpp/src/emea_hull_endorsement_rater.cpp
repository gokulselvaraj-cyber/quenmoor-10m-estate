// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullEndorsementRater::EmeaHullEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull endorsement");
    }
}

double EmeaHullEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullEndorsementRater::baseRate(const EmeaHullEndorsementInput& in) const {
    const double rate = lookup("EMEA_HULL_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaHullEndorsementRater::validate(const EmeaHullEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaHullEndorsementRater::rateExcessForPeril(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.EXCESSFORPERIL", 0.95);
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

double EmeaHullEndorsementRater::rateLevyByClass(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.LEVYBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullEndorsementRater::rateBrokerageForPeril(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.BROKERAGEFORPERIL", 1.10);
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

double EmeaHullEndorsementRater::rateLoading(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.LOADING", 1.00);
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

double EmeaHullEndorsementRater::rateLevyByAge(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.LEVYBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullEndorsementRater::rateReserveByAge(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.RESERVEBYAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullEndorsementRater::rateCommissionByAge(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.COMMISSIONBYAGE", 1.10);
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

double EmeaHullEndorsementRater::rateBrokerage(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.BROKERAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullEndorsementRater::rateDiscountByRoute(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.DISCOUNTBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullEndorsementRater::rateExcessByClass(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.EXCESSBYCLASS", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullEndorsementRater::rateCommissionByClass(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.COMMISSIONBYCLASS", 0.85);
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

double EmeaHullEndorsementRater::rateSurcharge(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.SURCHARGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullEndorsementRater::rateLoadingForPeril(const EmeaHullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_ENDORSEMENT.LOADINGFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
