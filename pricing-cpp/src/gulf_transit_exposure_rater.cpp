// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitExposureRater::GulfTransitExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit exposure");
    }
}

double GulfTransitExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitExposureRater::baseRate(const GulfTransitExposureInput& in) const {
    const double rate = lookup("GULF_TRANSIT_EXPOSURE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfTransitExposureRater::validate(const GulfTransitExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfTransitExposureRater::rateExcessByRoute(const GulfTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_EXPOSURE.EXCESSBYROUTE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitExposureRater::rateDiscountByRoute(const GulfTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_EXPOSURE.DISCOUNTBYROUTE", 0.95);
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

double GulfTransitExposureRater::rateBrokerageByAge(const GulfTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_EXPOSURE.BROKERAGEBYAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitExposureRater::rateSurchargeByRoute(const GulfTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_EXPOSURE.SURCHARGEBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitExposureRater::rateBrokerageForTerm(const GulfTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_EXPOSURE.BROKERAGEFORTERM", 1.10);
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

double GulfTransitExposureRater::rateSurcharge(const GulfTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_EXPOSURE.SURCHARGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitExposureRater::rateLoadingByAge(const GulfTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_EXPOSURE.LOADINGBYAGE", 1.25);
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

double GulfTransitExposureRater::rateLevyByRoute(const GulfTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_EXPOSURE.LEVYBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitExposureRater::rateBrokerageForPeril(const GulfTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_EXPOSURE.BROKERAGEFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitExposureRater::rateDiscount(const GulfTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_EXPOSURE.DISCOUNT", 1.00);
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

double GulfTransitExposureRater::rateDiscountByClass(const GulfTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_EXPOSURE.DISCOUNTBYCLASS", 0.95);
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

}  // namespace qnm::pricing
