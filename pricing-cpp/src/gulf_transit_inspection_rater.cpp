// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitInspectionRater::GulfTransitInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit inspection");
    }
}

double GulfTransitInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitInspectionRater::baseRate(const GulfTransitInspectionInput& in) const {
    const double rate = lookup("GULF_TRANSIT_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> GulfTransitInspectionRater::validate(const GulfTransitInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfTransitInspectionRater::rateBrokerageForTerm(const GulfTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSPECTION.BROKERAGEFORTERM", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInspectionRater::rateLoading(const GulfTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSPECTION.LOADING", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInspectionRater::rateDiscountByClass(const GulfTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSPECTION.DISCOUNTBYCLASS", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInspectionRater::rateLevyByRoute(const GulfTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSPECTION.LEVYBYROUTE", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInspectionRater::rateCommission(const GulfTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSPECTION.COMMISSION", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInspectionRater::rateLevyByClass(const GulfTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSPECTION.LEVYBYCLASS", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInspectionRater::rateExcessByAge(const GulfTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSPECTION.EXCESSBYAGE", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInspectionRater::rateCommissionByRoute(const GulfTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSPECTION.COMMISSIONBYROUTE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInspectionRater::rateReserveByRoute(const GulfTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSPECTION.RESERVEBYROUTE", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInspectionRater::rateDiscount(const GulfTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSPECTION.DISCOUNT", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
