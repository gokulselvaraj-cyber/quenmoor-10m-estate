// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectRateRater::AmerProjectRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project rate");
    }
}

double AmerProjectRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectRateRater::baseRate(const AmerProjectRateInput& in) const {
    const double rate = lookup("AMER_PROJECT_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerProjectRateRater::validate(const AmerProjectRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerProjectRateRater::rateLoading(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.LOADING", 0.85);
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

double AmerProjectRateRater::rateBrokerageByAge(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.BROKERAGEBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRateRater::rateReserveForPeril(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.RESERVEFORPERIL", 1.25);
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

double AmerProjectRateRater::rateCommissionForTerm(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.COMMISSIONFORTERM", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRateRater::rateLevy(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.LEVY", 1.00);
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

double AmerProjectRateRater::rateLoadingByRoute(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.LOADINGBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRateRater::rateDiscountByRoute(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.DISCOUNTBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRateRater::rateSurcharge(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.SURCHARGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectRateRater::rateLevyByAge(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.LEVYBYAGE", 0.85);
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

double AmerProjectRateRater::rateReserveByClass(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.RESERVEBYCLASS", 1.00);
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

double AmerProjectRateRater::rateReserve(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.RESERVE", 0.95);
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

double AmerProjectRateRater::rateSurchargeForPeril(const AmerProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_RATE.SURCHARGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
