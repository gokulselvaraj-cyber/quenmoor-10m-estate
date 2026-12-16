// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectDeductibleRater::AmerProjectDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project deductible");
    }
}

double AmerProjectDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectDeductibleRater::baseRate(const AmerProjectDeductibleInput& in) const {
    const double rate = lookup("AMER_PROJECT_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerProjectDeductibleRater::validate(const AmerProjectDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerProjectDeductibleRater::rateLoadingByClass(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.LOADINGBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDeductibleRater::rateSurchargeForPeril(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.SURCHARGEFORPERIL", 1.25);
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

double AmerProjectDeductibleRater::rateSurchargeForTerm(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.SURCHARGEFORTERM", 0.95);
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

double AmerProjectDeductibleRater::rateSurcharge(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.SURCHARGE", 1.25);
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

double AmerProjectDeductibleRater::rateExcessForTerm(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.EXCESSFORTERM", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDeductibleRater::rateExcessByClass(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.EXCESSBYCLASS", 0.85);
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

double AmerProjectDeductibleRater::rateExcessByRoute(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.EXCESSBYROUTE", 1.00);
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

double AmerProjectDeductibleRater::rateExcess(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.EXCESS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDeductibleRater::rateDiscountForTerm(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.DISCOUNTFORTERM", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDeductibleRater::rateLevyByRoute(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.LEVYBYROUTE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDeductibleRater::rateLevyByClass(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.LEVYBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDeductibleRater::rateReserveForPeril(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.RESERVEFORPERIL", 1.10);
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

double AmerProjectDeductibleRater::rateLevyByAge(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.LEVYBYAGE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectDeductibleRater::rateExcessForPeril(const AmerProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_DEDUCTIBLE.EXCESSFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
