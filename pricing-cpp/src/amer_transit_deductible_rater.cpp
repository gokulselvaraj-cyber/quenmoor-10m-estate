// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitDeductibleRater::AmerTransitDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit deductible");
    }
}

double AmerTransitDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitDeductibleRater::baseRate(const AmerTransitDeductibleInput& in) const {
    const double rate = lookup("AMER_TRANSIT_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerTransitDeductibleRater::validate(const AmerTransitDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerTransitDeductibleRater::rateReserveByClass(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.RESERVEBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDeductibleRater::rateCommissionForPeril(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.COMMISSIONFORPERIL", 0.85);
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

double AmerTransitDeductibleRater::rateLoadingByRoute(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.LOADINGBYROUTE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDeductibleRater::rateExcessByAge(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.EXCESSBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDeductibleRater::rateExcessForTerm(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.EXCESSFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDeductibleRater::rateExcessByClass(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.EXCESSBYCLASS", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDeductibleRater::rateCommissionByRoute(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.COMMISSIONBYROUTE", 1.10);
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

double AmerTransitDeductibleRater::rateExcessForPeril(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.EXCESSFORPERIL", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDeductibleRater::rateDiscount(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.DISCOUNT", 1.00);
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

double AmerTransitDeductibleRater::rateCommissionForTerm(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.COMMISSIONFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDeductibleRater::rateLevyForTerm(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.LEVYFORTERM", 1.25);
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

double AmerTransitDeductibleRater::rateSurchargeByAge(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.SURCHARGEBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitDeductibleRater::rateExcess(const AmerTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_DEDUCTIBLE.EXCESS", 1.00);
    if (in.sum_insured > 1000) {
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
