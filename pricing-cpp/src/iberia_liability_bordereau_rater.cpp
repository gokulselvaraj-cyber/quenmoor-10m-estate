// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityBordereauRater::IberiaLiabilityBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability bordereau");
    }
}

double IberiaLiabilityBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityBordereauRater::baseRate(const IberiaLiabilityBordereauInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityBordereauRater::validate(const IberiaLiabilityBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaLiabilityBordereauRater::rateLoadingByClass(const IberiaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BORDEREAU.LOADINGBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBordereauRater::rateDiscount(const IberiaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BORDEREAU.DISCOUNT", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBordereauRater::rateReserve(const IberiaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BORDEREAU.RESERVE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBordereauRater::rateExcessForPeril(const IberiaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BORDEREAU.EXCESSFORPERIL", 1.25);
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

double IberiaLiabilityBordereauRater::rateDiscountByAge(const IberiaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BORDEREAU.DISCOUNTBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBordereauRater::rateExcessByClass(const IberiaLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BORDEREAU.EXCESSBYCLASS", 0.95);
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

}  // namespace qnm::pricing
