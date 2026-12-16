// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitExposureRater::IberiaTransitExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit exposure");
    }
}

double IberiaTransitExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitExposureRater::baseRate(const IberiaTransitExposureInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaTransitExposureRater::validate(const IberiaTransitExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaTransitExposureRater::rateReserveByClass(const IberiaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXPOSURE.RESERVEBYCLASS", 1.25);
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

double IberiaTransitExposureRater::rateDiscountForPeril(const IberiaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXPOSURE.DISCOUNTFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitExposureRater::rateLevy(const IberiaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXPOSURE.LEVY", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitExposureRater::rateBrokerageByClass(const IberiaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXPOSURE.BROKERAGEBYCLASS", 0.95);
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

double IberiaTransitExposureRater::rateSurchargeForTerm(const IberiaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXPOSURE.SURCHARGEFORTERM", 0.95);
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

double IberiaTransitExposureRater::rateReserveByRoute(const IberiaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXPOSURE.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitExposureRater::rateDiscount(const IberiaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXPOSURE.DISCOUNT", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitExposureRater::rateBrokerage(const IberiaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_EXPOSURE.BROKERAGE", 1.25);
    if (in.deductible_amount > 50000) {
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
