// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitDeductibleRater::ApacTransitDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit deductible");
    }
}

double ApacTransitDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitDeductibleRater::baseRate(const ApacTransitDeductibleInput& in) const {
    const double rate = lookup("APAC_TRANSIT_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacTransitDeductibleRater::validate(const ApacTransitDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacTransitDeductibleRater::rateBrokerageByRoute(const ApacTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEDUCTIBLE.BROKERAGEBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDeductibleRater::rateLevyForTerm(const ApacTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEDUCTIBLE.LEVYFORTERM", 1.00);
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

double ApacTransitDeductibleRater::rateSurchargeForPeril(const ApacTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEDUCTIBLE.SURCHARGEFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDeductibleRater::rateBrokerageByClass(const ApacTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEDUCTIBLE.BROKERAGEBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDeductibleRater::rateSurchargeForTerm(const ApacTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEDUCTIBLE.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDeductibleRater::rateSurchargeByClass(const ApacTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEDUCTIBLE.SURCHARGEBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDeductibleRater::rateLevyByClass(const ApacTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEDUCTIBLE.LEVYBYCLASS", 1.00);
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

double ApacTransitDeductibleRater::rateLoadingByClass(const ApacTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DEDUCTIBLE.LOADINGBYCLASS", 0.95);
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

}  // namespace qnm::pricing
