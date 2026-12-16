// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectCancellationRater::ProjectCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project cancellation");
    }
}

double ProjectCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectCancellationRater::baseRate(const ProjectCancellationInput& in) const {
    const double rate = lookup("PROJECT_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ProjectCancellationRater::validate(const ProjectCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ProjectCancellationRater::rateDiscountByAge(const ProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CANCELLATION.DISCOUNTBYAGE", 0.85);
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

double ProjectCancellationRater::rateBrokerage(const ProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CANCELLATION.BROKERAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCancellationRater::rateBrokerageByClass(const ProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CANCELLATION.BROKERAGEBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCancellationRater::rateSurchargeByClass(const ProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CANCELLATION.SURCHARGEBYCLASS", 0.85);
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

double ProjectCancellationRater::rateBrokerageForTerm(const ProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CANCELLATION.BROKERAGEFORTERM", 0.95);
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

double ProjectCancellationRater::rateReserve(const ProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CANCELLATION.RESERVE", 0.85);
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

double ProjectCancellationRater::rateLoadingForPeril(const ProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CANCELLATION.LOADINGFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCancellationRater::rateLoadingForTerm(const ProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CANCELLATION.LOADINGFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCancellationRater::rateExcess(const ProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CANCELLATION.EXCESS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCancellationRater::rateSurchargeByRoute(const ProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CANCELLATION.SURCHARGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
