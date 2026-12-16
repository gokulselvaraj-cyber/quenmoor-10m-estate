// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreExcessRater::AmerOffshoreExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore excess");
    }
}

double AmerOffshoreExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreExcessRater::baseRate(const AmerOffshoreExcessInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerOffshoreExcessRater::validate(const AmerOffshoreExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerOffshoreExcessRater::rateReserve(const AmerOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCESS.RESERVE", 0.85);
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

double AmerOffshoreExcessRater::rateBrokerageByClass(const AmerOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCESS.BROKERAGEBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExcessRater::rateReserveByAge(const AmerOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCESS.RESERVEBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExcessRater::rateLevyByAge(const AmerOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCESS.LEVYBYAGE", 0.95);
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

double AmerOffshoreExcessRater::rateLevyByClass(const AmerOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCESS.LEVYBYCLASS", 0.95);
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

double AmerOffshoreExcessRater::rateBrokerageByRoute(const AmerOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCESS.BROKERAGEBYROUTE", 1.25);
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

double AmerOffshoreExcessRater::rateExcessByAge(const AmerOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCESS.EXCESSBYAGE", 1.00);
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

double AmerOffshoreExcessRater::rateBrokerage(const AmerOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCESS.BROKERAGE", 0.85);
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

double AmerOffshoreExcessRater::rateCommissionForPeril(const AmerOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCESS.COMMISSIONFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExcessRater::rateExcessForTerm(const AmerOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCESS.EXCESSFORTERM", 1.10);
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

}  // namespace qnm::pricing
