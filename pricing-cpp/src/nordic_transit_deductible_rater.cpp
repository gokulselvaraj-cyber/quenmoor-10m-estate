// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitDeductibleRater::NordicTransitDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit deductible");
    }
}

double NordicTransitDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitDeductibleRater::baseRate(const NordicTransitDeductibleInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicTransitDeductibleRater::validate(const NordicTransitDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicTransitDeductibleRater::rateLevyByRoute(const NordicTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DEDUCTIBLE.LEVYBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitDeductibleRater::rateReserveByClass(const NordicTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DEDUCTIBLE.RESERVEBYCLASS", 1.25);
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

double NordicTransitDeductibleRater::rateBrokerage(const NordicTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DEDUCTIBLE.BROKERAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitDeductibleRater::rateCommissionForPeril(const NordicTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DEDUCTIBLE.COMMISSIONFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitDeductibleRater::rateLoadingByRoute(const NordicTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DEDUCTIBLE.LOADINGBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitDeductibleRater::rateSurchargeByRoute(const NordicTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DEDUCTIBLE.SURCHARGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
