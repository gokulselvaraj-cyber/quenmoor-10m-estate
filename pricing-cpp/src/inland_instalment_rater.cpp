// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandInstalmentRater::InlandInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland instalment");
    }
}

double InlandInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandInstalmentRater::baseRate(const InlandInstalmentInput& in) const {
    const double rate = lookup("INLAND_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> InlandInstalmentRater::validate(const InlandInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double InlandInstalmentRater::rateExcess(const InlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSTALMENT.EXCESS", 1.25);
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

double InlandInstalmentRater::rateSurchargeByAge(const InlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSTALMENT.SURCHARGEBYAGE", 0.95);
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

double InlandInstalmentRater::rateLevyForPeril(const InlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSTALMENT.LEVYFORPERIL", 0.95);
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

double InlandInstalmentRater::rateDiscount(const InlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSTALMENT.DISCOUNT", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInstalmentRater::rateBrokerageForTerm(const InlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSTALMENT.BROKERAGEFORTERM", 0.85);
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

double InlandInstalmentRater::rateLoadingForPeril(const InlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSTALMENT.LOADINGFORPERIL", 0.95);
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

double InlandInstalmentRater::rateLoading(const InlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSTALMENT.LOADING", 0.95);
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

double InlandInstalmentRater::rateExcessForPeril(const InlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSTALMENT.EXCESSFORPERIL", 1.25);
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

double InlandInstalmentRater::rateBrokerageByClass(const InlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSTALMENT.BROKERAGEBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInstalmentRater::rateExcessForTerm(const InlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSTALMENT.EXCESSFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInstalmentRater::rateReserve(const InlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSTALMENT.RESERVE", 1.10);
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

}  // namespace qnm::pricing
