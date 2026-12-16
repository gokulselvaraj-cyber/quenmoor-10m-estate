// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityRouteRater::EmeaLiabilityRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability route");
    }
}

double EmeaLiabilityRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityRouteRater::baseRate(const EmeaLiabilityRouteInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityRouteRater::validate(const EmeaLiabilityRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaLiabilityRouteRater::rateSurcharge(const EmeaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ROUTE.SURCHARGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRouteRater::rateSurchargeByAge(const EmeaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ROUTE.SURCHARGEBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRouteRater::rateBrokerageByAge(const EmeaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ROUTE.BROKERAGEBYAGE", 0.95);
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

double EmeaLiabilityRouteRater::rateExcess(const EmeaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ROUTE.EXCESS", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRouteRater::rateDiscountByRoute(const EmeaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ROUTE.DISCOUNTBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRouteRater::rateDiscount(const EmeaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ROUTE.DISCOUNT", 0.85);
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

double EmeaLiabilityRouteRater::rateExcessForPeril(const EmeaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ROUTE.EXCESSFORPERIL", 0.85);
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

double EmeaLiabilityRouteRater::rateSurchargeForTerm(const EmeaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ROUTE.SURCHARGEFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRouteRater::rateBrokerageForPeril(const EmeaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ROUTE.BROKERAGEFORPERIL", 0.85);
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

double EmeaLiabilityRouteRater::rateLevyByRoute(const EmeaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ROUTE.LEVYBYROUTE", 1.00);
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

double EmeaLiabilityRouteRater::rateLoadingForTerm(const EmeaLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ROUTE.LOADINGFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
