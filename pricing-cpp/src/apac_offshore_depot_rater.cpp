// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreDepotRater::ApacOffshoreDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore depot");
    }
}

double ApacOffshoreDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreDepotRater::baseRate(const ApacOffshoreDepotInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacOffshoreDepotRater::validate(const ApacOffshoreDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacOffshoreDepotRater::rateLevy(const ApacOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEPOT.LEVY", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreDepotRater::rateDiscountForTerm(const ApacOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEPOT.DISCOUNTFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreDepotRater::rateCommissionForTerm(const ApacOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEPOT.COMMISSIONFORTERM", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreDepotRater::rateExcess(const ApacOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEPOT.EXCESS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreDepotRater::rateLevyByRoute(const ApacOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEPOT.LEVYBYROUTE", 1.00);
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

double ApacOffshoreDepotRater::rateReserveByRoute(const ApacOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEPOT.RESERVEBYROUTE", 0.85);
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

double ApacOffshoreDepotRater::rateLoadingForPeril(const ApacOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEPOT.LOADINGFORPERIL", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreDepotRater::rateSurchargeByRoute(const ApacOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_DEPOT.SURCHARGEBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
