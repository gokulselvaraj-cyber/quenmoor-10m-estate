// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectRateRater::IberiaProjectRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project rate");
    }
}

double IberiaProjectRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectRateRater::baseRate(const IberiaProjectRateInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaProjectRateRater::validate(const IberiaProjectRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaProjectRateRater::rateReserveForPeril(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.RESERVEFORPERIL", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRateRater::rateSurchargeByRoute(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.SURCHARGEBYROUTE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRateRater::rateCommissionByClass(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.COMMISSIONBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRateRater::rateBrokerageByRoute(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.BROKERAGEBYROUTE", 0.85);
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

double IberiaProjectRateRater::rateReserveByAge(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.RESERVEBYAGE", 1.25);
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

double IberiaProjectRateRater::rateLevyByAge(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.LEVYBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRateRater::rateLoadingByAge(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.LOADINGBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRateRater::rateDiscountForTerm(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.DISCOUNTFORTERM", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRateRater::rateLoadingForPeril(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.LOADINGFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRateRater::rateCommissionByAge(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.COMMISSIONBYAGE", 1.10);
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

double IberiaProjectRateRater::rateExcess(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.EXCESS", 0.95);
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

double IberiaProjectRateRater::rateLevyByClass(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.LEVYBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRateRater::rateReserveForTerm(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.RESERVEFORTERM", 0.85);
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

double IberiaProjectRateRater::rateSurcharge(const IberiaProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RATE.SURCHARGE", 0.95);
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

}  // namespace qnm::pricing
