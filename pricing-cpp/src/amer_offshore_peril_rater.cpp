// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshorePerilRater::AmerOffshorePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore peril");
    }
}

double AmerOffshorePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshorePerilRater::baseRate(const AmerOffshorePerilInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerOffshorePerilRater::validate(const AmerOffshorePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerOffshorePerilRater::rateLevyByRoute(const AmerOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PERIL.LEVYBYROUTE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePerilRater::rateSurchargeByRoute(const AmerOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PERIL.SURCHARGEBYROUTE", 1.00);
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

double AmerOffshorePerilRater::rateSurchargeForPeril(const AmerOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PERIL.SURCHARGEFORPERIL", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePerilRater::rateReserve(const AmerOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PERIL.RESERVE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshorePerilRater::rateReserveByAge(const AmerOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_PERIL.RESERVEBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
