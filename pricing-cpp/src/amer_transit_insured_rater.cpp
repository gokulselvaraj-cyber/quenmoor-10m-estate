// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitInsuredRater::AmerTransitInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit insured");
    }
}

double AmerTransitInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitInsuredRater::baseRate(const AmerTransitInsuredInput& in) const {
    const double rate = lookup("AMER_TRANSIT_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerTransitInsuredRater::validate(const AmerTransitInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerTransitInsuredRater::rateLevyForPeril(const AmerTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSURED.LEVYFORPERIL", 1.25);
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

double AmerTransitInsuredRater::rateSurcharge(const AmerTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSURED.SURCHARGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitInsuredRater::rateDiscountByClass(const AmerTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSURED.DISCOUNTBYCLASS", 1.10);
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

double AmerTransitInsuredRater::rateReserveByClass(const AmerTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSURED.RESERVEBYCLASS", 0.85);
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

double AmerTransitInsuredRater::rateDiscountForPeril(const AmerTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSURED.DISCOUNTFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitInsuredRater::rateDiscountByAge(const AmerTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSURED.DISCOUNTBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitInsuredRater::rateBrokerageForTerm(const AmerTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSURED.BROKERAGEFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitInsuredRater::rateSurchargeForTerm(const AmerTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSURED.SURCHARGEFORTERM", 1.00);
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

double AmerTransitInsuredRater::rateBrokerageForPeril(const AmerTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSURED.BROKERAGEFORPERIL", 0.95);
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

double AmerTransitInsuredRater::rateCommission(const AmerTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSURED.COMMISSION", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
