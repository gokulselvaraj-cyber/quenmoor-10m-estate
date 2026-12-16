// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandBordereauRater::AmerInlandBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland bordereau");
    }
}

double AmerInlandBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandBordereauRater::baseRate(const AmerInlandBordereauInput& in) const {
    const double rate = lookup("AMER_INLAND_BORDEREAU.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerInlandBordereauRater::validate(const AmerInlandBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerInlandBordereauRater::rateLoadingByAge(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.LOADINGBYAGE", 1.25);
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

double AmerInlandBordereauRater::rateLevyForPeril(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.LEVYFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandBordereauRater::rateExcessForPeril(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.EXCESSFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandBordereauRater::rateDiscountByClass(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.DISCOUNTBYCLASS", 1.00);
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

double AmerInlandBordereauRater::rateSurchargeByAge(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.SURCHARGEBYAGE", 0.85);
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

double AmerInlandBordereauRater::rateDiscountByRoute(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.DISCOUNTBYROUTE", 0.95);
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

double AmerInlandBordereauRater::rateCommissionForPeril(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.COMMISSIONFORPERIL", 0.95);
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

double AmerInlandBordereauRater::rateLevyForTerm(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.LEVYFORTERM", 1.00);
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

double AmerInlandBordereauRater::rateLoading(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.LOADING", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandBordereauRater::rateLoadingForPeril(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.LOADINGFORPERIL", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandBordereauRater::rateSurchargeForPeril(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandBordereauRater::rateReserveForTerm(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.RESERVEFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandBordereauRater::rateLevy(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.LEVY", 0.85);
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

double AmerInlandBordereauRater::rateSurcharge(const AmerInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_BORDEREAU.SURCHARGE", 0.85);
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

}  // namespace qnm::pricing
