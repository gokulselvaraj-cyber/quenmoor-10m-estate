// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitCommissionRater::ApacTransitCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit commission");
    }
}

double ApacTransitCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitCommissionRater::baseRate(const ApacTransitCommissionInput& in) const {
    const double rate = lookup("APAC_TRANSIT_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacTransitCommissionRater::validate(const ApacTransitCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacTransitCommissionRater::rateCommissionByClass(const ApacTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COMMISSION.COMMISSIONBYCLASS", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCommissionRater::rateDiscountByRoute(const ApacTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COMMISSION.DISCOUNTBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCommissionRater::rateLevyByClass(const ApacTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COMMISSION.LEVYBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCommissionRater::rateBrokerage(const ApacTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COMMISSION.BROKERAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCommissionRater::rateSurcharge(const ApacTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COMMISSION.SURCHARGE", 1.00);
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

double ApacTransitCommissionRater::rateLoading(const ApacTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COMMISSION.LOADING", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCommissionRater::rateCommission(const ApacTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COMMISSION.COMMISSION", 0.95);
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

double ApacTransitCommissionRater::rateExcessByRoute(const ApacTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COMMISSION.EXCESSBYROUTE", 1.10);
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

double ApacTransitCommissionRater::rateLoadingByClass(const ApacTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COMMISSION.LOADINGBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCommissionRater::rateSurchargeForTerm(const ApacTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COMMISSION.SURCHARGEFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCommissionRater::rateDiscountForTerm(const ApacTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COMMISSION.DISCOUNTFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
