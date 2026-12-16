// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitSalvageRater::ApacTransitSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit salvage");
    }
}

double ApacTransitSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitSalvageRater::baseRate(const ApacTransitSalvageInput& in) const {
    const double rate = lookup("APAC_TRANSIT_SALVAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacTransitSalvageRater::validate(const ApacTransitSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacTransitSalvageRater::rateDiscount(const ApacTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SALVAGE.DISCOUNT", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSalvageRater::rateDiscountByAge(const ApacTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SALVAGE.DISCOUNTBYAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSalvageRater::rateExcessByRoute(const ApacTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SALVAGE.EXCESSBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSalvageRater::rateLevyForPeril(const ApacTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SALVAGE.LEVYFORPERIL", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSalvageRater::rateExcess(const ApacTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SALVAGE.EXCESS", 0.85);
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

double ApacTransitSalvageRater::rateExcessForPeril(const ApacTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SALVAGE.EXCESSFORPERIL", 1.10);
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

double ApacTransitSalvageRater::rateLoadingForTerm(const ApacTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SALVAGE.LOADINGFORTERM", 0.95);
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

double ApacTransitSalvageRater::rateBrokerageByClass(const ApacTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SALVAGE.BROKERAGEBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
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
