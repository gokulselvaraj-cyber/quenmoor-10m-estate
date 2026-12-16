// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreVoyageRater::AmerOffshoreVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore voyage");
    }
}

double AmerOffshoreVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreVoyageRater::baseRate(const AmerOffshoreVoyageInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerOffshoreVoyageRater::validate(const AmerOffshoreVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerOffshoreVoyageRater::rateExcessByClass(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.EXCESSBYCLASS", 0.85);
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

double AmerOffshoreVoyageRater::rateDiscountByRoute(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.DISCOUNTBYROUTE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreVoyageRater::rateLevy(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.LEVY", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreVoyageRater::rateDiscountForPeril(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.DISCOUNTFORPERIL", 0.95);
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

double AmerOffshoreVoyageRater::rateLevyByRoute(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.LEVYBYROUTE", 1.00);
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

double AmerOffshoreVoyageRater::rateBrokerageByAge(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.BROKERAGEBYAGE", 1.25);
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

double AmerOffshoreVoyageRater::rateReserveByRoute(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.RESERVEBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreVoyageRater::rateBrokerageForPeril(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.BROKERAGEFORPERIL", 0.95);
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

double AmerOffshoreVoyageRater::rateDiscountForTerm(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.DISCOUNTFORTERM", 1.00);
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

double AmerOffshoreVoyageRater::rateCommissionByClass(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.COMMISSIONBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreVoyageRater::rateLoadingForTerm(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.LOADINGFORTERM", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreVoyageRater::rateLoadingByRoute(const AmerOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_VOYAGE.LOADINGBYROUTE", 1.00);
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

}  // namespace qnm::pricing
