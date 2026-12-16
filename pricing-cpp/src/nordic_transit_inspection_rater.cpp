// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitInspectionRater::NordicTransitInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit inspection");
    }
}

double NordicTransitInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitInspectionRater::baseRate(const NordicTransitInspectionInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicTransitInspectionRater::validate(const NordicTransitInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicTransitInspectionRater::rateBrokerageByRoute(const NordicTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSPECTION.BROKERAGEBYROUTE", 0.95);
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

double NordicTransitInspectionRater::rateExcessByAge(const NordicTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSPECTION.EXCESSBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInspectionRater::rateBrokerageForPeril(const NordicTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSPECTION.BROKERAGEFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInspectionRater::rateLoadingByClass(const NordicTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSPECTION.LOADINGBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInspectionRater::rateSurcharge(const NordicTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSPECTION.SURCHARGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInspectionRater::rateExcess(const NordicTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSPECTION.EXCESS", 1.10);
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

double NordicTransitInspectionRater::rateExcessForTerm(const NordicTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSPECTION.EXCESSFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInspectionRater::rateBrokerageByAge(const NordicTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSPECTION.BROKERAGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
