// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreBordereauRater::OffshoreBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore bordereau");
    }
}

double OffshoreBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreBordereauRater::baseRate(const OffshoreBordereauInput& in) const {
    const double rate = lookup("OFFSHORE_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> OffshoreBordereauRater::validate(const OffshoreBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double OffshoreBordereauRater::rateBrokerageByClass(const OffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_BORDEREAU.BROKERAGEBYCLASS", 1.10);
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

double OffshoreBordereauRater::rateLoadingForPeril(const OffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_BORDEREAU.LOADINGFORPERIL", 1.25);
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

double OffshoreBordereauRater::rateLoadingForTerm(const OffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_BORDEREAU.LOADINGFORTERM", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreBordereauRater::rateExcessByClass(const OffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_BORDEREAU.EXCESSBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreBordereauRater::rateReserveForPeril(const OffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_BORDEREAU.RESERVEFORPERIL", 0.85);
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

double OffshoreBordereauRater::rateLoadingByRoute(const OffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_BORDEREAU.LOADINGBYROUTE", 0.95);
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

double OffshoreBordereauRater::rateSurchargeForTerm(const OffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_BORDEREAU.SURCHARGEFORTERM", 0.85);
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

}  // namespace qnm::pricing
