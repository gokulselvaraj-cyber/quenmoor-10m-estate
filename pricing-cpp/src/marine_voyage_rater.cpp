// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineVoyageRater::MarineVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine voyage");
    }
}

double MarineVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineVoyageRater::baseRate(const MarineVoyageInput& in) const {
    const double rate = lookup("MARINE_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> MarineVoyageRater::validate(const MarineVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double MarineVoyageRater::rateReserveForPeril(const MarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VOYAGE.RESERVEFORPERIL", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineVoyageRater::rateLoadingByAge(const MarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VOYAGE.LOADINGBYAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineVoyageRater::rateCommissionByRoute(const MarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VOYAGE.COMMISSIONBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineVoyageRater::rateBrokerageByAge(const MarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VOYAGE.BROKERAGEBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineVoyageRater::rateCommission(const MarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VOYAGE.COMMISSION", 1.00);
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

double MarineVoyageRater::rateSurchargeForTerm(const MarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_VOYAGE.SURCHARGEFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
