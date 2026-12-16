// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreCancellationRater::AmerOffshoreCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore cancellation");
    }
}

double AmerOffshoreCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreCancellationRater::baseRate(const AmerOffshoreCancellationInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerOffshoreCancellationRater::validate(const AmerOffshoreCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerOffshoreCancellationRater::rateSurchargeByAge(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.SURCHARGEBYAGE", 1.25);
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

double AmerOffshoreCancellationRater::rateSurchargeByRoute(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.SURCHARGEBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCancellationRater::rateSurchargeForPeril(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.SURCHARGEFORPERIL", 0.85);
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

double AmerOffshoreCancellationRater::rateLevyByClass(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.LEVYBYCLASS", 1.25);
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

double AmerOffshoreCancellationRater::rateReserveByClass(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.RESERVEBYCLASS", 0.85);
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

double AmerOffshoreCancellationRater::rateLoadingByAge(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.LOADINGBYAGE", 0.85);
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

double AmerOffshoreCancellationRater::rateReserveByAge(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.RESERVEBYAGE", 1.25);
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

double AmerOffshoreCancellationRater::rateLoadingByClass(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.LOADINGBYCLASS", 1.25);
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

double AmerOffshoreCancellationRater::rateBrokerageByRoute(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.BROKERAGEBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCancellationRater::rateExcessForTerm(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.EXCESSFORTERM", 1.00);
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

double AmerOffshoreCancellationRater::rateLevyForTerm(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.LEVYFORTERM", 1.25);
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

double AmerOffshoreCancellationRater::rateCommissionByClass(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.COMMISSIONBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCancellationRater::rateCommissionForTerm(const AmerOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CANCELLATION.COMMISSIONFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
