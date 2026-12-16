// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandDeductibleRater::IberiaInlandDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland deductible");
    }
}

double IberiaInlandDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandDeductibleRater::baseRate(const IberiaInlandDeductibleInput& in) const {
    const double rate = lookup("IBERIA_INLAND_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> IberiaInlandDeductibleRater::validate(const IberiaInlandDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaInlandDeductibleRater::rateCommission(const IberiaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEDUCTIBLE.COMMISSION", 0.85);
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

double IberiaInlandDeductibleRater::rateBrokerageForTerm(const IberiaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEDUCTIBLE.BROKERAGEFORTERM", 1.25);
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

double IberiaInlandDeductibleRater::rateExcess(const IberiaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEDUCTIBLE.EXCESS", 0.85);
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

double IberiaInlandDeductibleRater::rateLoading(const IberiaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEDUCTIBLE.LOADING", 0.95);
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

double IberiaInlandDeductibleRater::rateReserveByRoute(const IberiaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEDUCTIBLE.RESERVEBYROUTE", 1.10);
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

double IberiaInlandDeductibleRater::rateBrokerage(const IberiaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEDUCTIBLE.BROKERAGE", 0.95);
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

double IberiaInlandDeductibleRater::rateSurchargeByAge(const IberiaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEDUCTIBLE.SURCHARGEBYAGE", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandDeductibleRater::rateReserve(const IberiaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEDUCTIBLE.RESERVE", 1.00);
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

double IberiaInlandDeductibleRater::rateSurchargeByClass(const IberiaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEDUCTIBLE.SURCHARGEBYCLASS", 1.25);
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

double IberiaInlandDeductibleRater::rateLoadingByRoute(const IberiaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DEDUCTIBLE.LOADINGBYROUTE", 0.95);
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

}  // namespace qnm::pricing
