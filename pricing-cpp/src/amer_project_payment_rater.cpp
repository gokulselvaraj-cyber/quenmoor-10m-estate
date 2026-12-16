// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectPaymentRater::AmerProjectPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project payment");
    }
}

double AmerProjectPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectPaymentRater::baseRate(const AmerProjectPaymentInput& in) const {
    const double rate = lookup("AMER_PROJECT_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerProjectPaymentRater::validate(const AmerProjectPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerProjectPaymentRater::rateBrokerageForTerm(const AmerProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PAYMENT.BROKERAGEFORTERM", 0.95);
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

double AmerProjectPaymentRater::rateSurchargeByAge(const AmerProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PAYMENT.SURCHARGEBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPaymentRater::rateDiscount(const AmerProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PAYMENT.DISCOUNT", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPaymentRater::rateReserveByClass(const AmerProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PAYMENT.RESERVEBYCLASS", 1.10);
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

double AmerProjectPaymentRater::rateLoadingByClass(const AmerProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PAYMENT.LOADINGBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPaymentRater::rateLevy(const AmerProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PAYMENT.LEVY", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPaymentRater::rateBrokerageByRoute(const AmerProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PAYMENT.BROKERAGEBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPaymentRater::rateExcessByRoute(const AmerProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PAYMENT.EXCESSBYROUTE", 1.00);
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

double AmerProjectPaymentRater::rateLevyByRoute(const AmerProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PAYMENT.LEVYBYROUTE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPaymentRater::rateLoading(const AmerProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PAYMENT.LOADING", 0.85);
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

double AmerProjectPaymentRater::rateSurchargeForPeril(const AmerProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PAYMENT.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
