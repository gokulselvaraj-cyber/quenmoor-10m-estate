// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreSalvageRater::GulfOffshoreSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore salvage");
    }
}

double GulfOffshoreSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreSalvageRater::baseRate(const GulfOffshoreSalvageInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfOffshoreSalvageRater::validate(const GulfOffshoreSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfOffshoreSalvageRater::rateExcess(const GulfOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SALVAGE.EXCESS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreSalvageRater::rateLoadingForTerm(const GulfOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SALVAGE.LOADINGFORTERM", 0.85);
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

double GulfOffshoreSalvageRater::rateDiscountByRoute(const GulfOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SALVAGE.DISCOUNTBYROUTE", 0.85);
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

double GulfOffshoreSalvageRater::rateSurcharge(const GulfOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SALVAGE.SURCHARGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreSalvageRater::rateSurchargeForTerm(const GulfOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SALVAGE.SURCHARGEFORTERM", 0.95);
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

double GulfOffshoreSalvageRater::rateSurchargeByRoute(const GulfOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SALVAGE.SURCHARGEBYROUTE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreSalvageRater::rateLoadingByAge(const GulfOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SALVAGE.LOADINGBYAGE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
