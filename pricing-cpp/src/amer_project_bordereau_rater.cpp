// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectBordereauRater::AmerProjectBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project bordereau");
    }
}

double AmerProjectBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectBordereauRater::baseRate(const AmerProjectBordereauInput& in) const {
    const double rate = lookup("AMER_PROJECT_BORDEREAU.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerProjectBordereauRater::validate(const AmerProjectBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerProjectBordereauRater::rateExcessByClass(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.EXCESSBYCLASS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBordereauRater::rateReserveByRoute(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.RESERVEBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBordereauRater::rateReserveForPeril(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.RESERVEFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBordereauRater::rateLevyForPeril(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.LEVYFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBordereauRater::rateLevyForTerm(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.LEVYFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBordereauRater::rateCommissionByAge(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.COMMISSIONBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBordereauRater::rateLoadingForTerm(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.LOADINGFORTERM", 1.00);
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

double AmerProjectBordereauRater::rateSurchargeForTerm(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.SURCHARGEFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBordereauRater::rateBrokerageByRoute(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.BROKERAGEBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBordereauRater::rateLoadingByClass(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.LOADINGBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBordereauRater::rateExcessByRoute(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.EXCESSBYROUTE", 1.00);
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

double AmerProjectBordereauRater::rateSurcharge(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.SURCHARGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectBordereauRater::rateDiscountForPeril(const AmerProjectBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_BORDEREAU.DISCOUNTFORPERIL", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
