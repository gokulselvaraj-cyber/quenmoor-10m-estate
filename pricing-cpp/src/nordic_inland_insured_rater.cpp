// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandInsuredRater::NordicInlandInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland insured");
    }
}

double NordicInlandInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandInsuredRater::baseRate(const NordicInlandInsuredInput& in) const {
    const double rate = lookup("NORDIC_INLAND_INSURED.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicInlandInsuredRater::validate(const NordicInlandInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicInlandInsuredRater::rateLoadingByAge(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.LOADINGBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInsuredRater::rateCommission(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.COMMISSION", 1.25);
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

double NordicInlandInsuredRater::rateExcessByClass(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.EXCESSBYCLASS", 0.95);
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

double NordicInlandInsuredRater::rateCommissionForTerm(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.COMMISSIONFORTERM", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInsuredRater::rateLevyByRoute(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.LEVYBYROUTE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInsuredRater::rateReserveByClass(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.RESERVEBYCLASS", 0.85);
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

double NordicInlandInsuredRater::rateCommissionForPeril(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.COMMISSIONFORPERIL", 0.85);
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

double NordicInlandInsuredRater::rateExcessForTerm(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.EXCESSFORTERM", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInsuredRater::rateExcess(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.EXCESS", 1.25);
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

double NordicInlandInsuredRater::rateLoadingByRoute(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.LOADINGBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInsuredRater::rateDiscountForPeril(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.DISCOUNTFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInsuredRater::rateDiscountForTerm(const NordicInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSURED.DISCOUNTFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
