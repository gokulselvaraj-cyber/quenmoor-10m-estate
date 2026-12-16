// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandVoyageRater::EmeaInlandVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland voyage");
    }
}

double EmeaInlandVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandVoyageRater::baseRate(const EmeaInlandVoyageInput& in) const {
    const double rate = lookup("EMEA_INLAND_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaInlandVoyageRater::validate(const EmeaInlandVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaInlandVoyageRater::rateExcessByRoute(const EmeaInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VOYAGE.EXCESSBYROUTE", 0.95);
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

double EmeaInlandVoyageRater::rateSurchargeForTerm(const EmeaInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VOYAGE.SURCHARGEFORTERM", 1.00);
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

double EmeaInlandVoyageRater::rateExcessForTerm(const EmeaInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VOYAGE.EXCESSFORTERM", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandVoyageRater::rateLevyForPeril(const EmeaInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VOYAGE.LEVYFORPERIL", 0.85);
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

double EmeaInlandVoyageRater::rateCommissionByAge(const EmeaInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VOYAGE.COMMISSIONBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandVoyageRater::rateReserveForPeril(const EmeaInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VOYAGE.RESERVEFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandVoyageRater::rateReserveByRoute(const EmeaInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VOYAGE.RESERVEBYROUTE", 0.95);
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

double EmeaInlandVoyageRater::rateCommission(const EmeaInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VOYAGE.COMMISSION", 1.00);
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

double EmeaInlandVoyageRater::rateLevy(const EmeaInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VOYAGE.LEVY", 0.85);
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

}  // namespace qnm::pricing
