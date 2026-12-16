// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitSalvageRater::AmerTransitSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit salvage");
    }
}

double AmerTransitSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitSalvageRater::baseRate(const AmerTransitSalvageInput& in) const {
    const double rate = lookup("AMER_TRANSIT_SALVAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerTransitSalvageRater::validate(const AmerTransitSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerTransitSalvageRater::rateLevyByClass(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.LEVYBYCLASS", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSalvageRater::rateLevyForPeril(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.LEVYFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSalvageRater::rateSurchargeByClass(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.SURCHARGEBYCLASS", 1.25);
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

double AmerTransitSalvageRater::rateSurcharge(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.SURCHARGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSalvageRater::rateReserveByAge(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.RESERVEBYAGE", 1.10);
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

double AmerTransitSalvageRater::rateExcessForTerm(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.EXCESSFORTERM", 1.25);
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

double AmerTransitSalvageRater::rateCommissionByAge(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.COMMISSIONBYAGE", 1.10);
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

double AmerTransitSalvageRater::rateDiscountByAge(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.DISCOUNTBYAGE", 1.10);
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

double AmerTransitSalvageRater::rateDiscountForPeril(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.DISCOUNTFORPERIL", 1.25);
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

double AmerTransitSalvageRater::rateLoadingForPeril(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.LOADINGFORPERIL", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSalvageRater::rateCommissionForPeril(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.COMMISSIONFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSalvageRater::rateCommission(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.COMMISSION", 1.10);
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

double AmerTransitSalvageRater::rateBrokerageForTerm(const AmerTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SALVAGE.BROKERAGEFORTERM", 1.10);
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

}  // namespace qnm::pricing
