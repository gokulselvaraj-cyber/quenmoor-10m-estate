// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandBordereauRater::InlandBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland bordereau");
    }
}

double InlandBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandBordereauRater::baseRate(const InlandBordereauInput& in) const {
    const double rate = lookup("INLAND_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> InlandBordereauRater::validate(const InlandBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double InlandBordereauRater::rateSurchargeByRoute(const InlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_BORDEREAU.SURCHARGEBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandBordereauRater::rateLoadingByRoute(const InlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_BORDEREAU.LOADINGBYROUTE", 1.10);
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

double InlandBordereauRater::rateDiscountByAge(const InlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_BORDEREAU.DISCOUNTBYAGE", 0.85);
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

double InlandBordereauRater::rateLevyByAge(const InlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_BORDEREAU.LEVYBYAGE", 0.85);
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

double InlandBordereauRater::rateBrokerageByAge(const InlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_BORDEREAU.BROKERAGEBYAGE", 1.00);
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

double InlandBordereauRater::rateReserveByRoute(const InlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_BORDEREAU.RESERVEBYROUTE", 1.25);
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

}  // namespace qnm::pricing
