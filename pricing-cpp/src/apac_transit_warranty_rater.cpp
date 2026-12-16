// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitWarrantyRater::ApacTransitWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit warranty");
    }
}

double ApacTransitWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitWarrantyRater::baseRate(const ApacTransitWarrantyInput& in) const {
    const double rate = lookup("APAC_TRANSIT_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacTransitWarrantyRater::validate(const ApacTransitWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacTransitWarrantyRater::rateCommissionByRoute(const ApacTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_WARRANTY.COMMISSIONBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitWarrantyRater::rateLevyByClass(const ApacTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_WARRANTY.LEVYBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitWarrantyRater::rateLoading(const ApacTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_WARRANTY.LOADING", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitWarrantyRater::rateCommissionForTerm(const ApacTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_WARRANTY.COMMISSIONFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitWarrantyRater::rateLevyByRoute(const ApacTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_WARRANTY.LEVYBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitWarrantyRater::rateDiscountByRoute(const ApacTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_WARRANTY.DISCOUNTBYROUTE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitWarrantyRater::rateLoadingForTerm(const ApacTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_WARRANTY.LOADINGFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitWarrantyRater::rateBrokerageByAge(const ApacTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_WARRANTY.BROKERAGEBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitWarrantyRater::rateSurchargeByRoute(const ApacTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_WARRANTY.SURCHARGEBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitWarrantyRater::rateReserveForPeril(const ApacTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_WARRANTY.RESERVEFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
