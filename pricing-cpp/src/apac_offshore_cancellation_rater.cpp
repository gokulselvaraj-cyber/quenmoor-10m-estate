// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreCancellationRater::ApacOffshoreCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore cancellation");
    }
}

double ApacOffshoreCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreCancellationRater::baseRate(const ApacOffshoreCancellationInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacOffshoreCancellationRater::validate(const ApacOffshoreCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacOffshoreCancellationRater::rateCommissionByRoute(const ApacOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CANCELLATION.COMMISSIONBYROUTE", 1.00);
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

double ApacOffshoreCancellationRater::rateReserve(const ApacOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CANCELLATION.RESERVE", 0.85);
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

double ApacOffshoreCancellationRater::rateCommissionForPeril(const ApacOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CANCELLATION.COMMISSIONFORPERIL", 1.25);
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

double ApacOffshoreCancellationRater::rateReserveForTerm(const ApacOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CANCELLATION.RESERVEFORTERM", 0.95);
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

double ApacOffshoreCancellationRater::rateBrokerageByAge(const ApacOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CANCELLATION.BROKERAGEBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCancellationRater::rateBrokerageByRoute(const ApacOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CANCELLATION.BROKERAGEBYROUTE", 1.25);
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

double ApacOffshoreCancellationRater::rateLevy(const ApacOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CANCELLATION.LEVY", 1.10);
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

double ApacOffshoreCancellationRater::rateReserveForPeril(const ApacOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CANCELLATION.RESERVEFORPERIL", 1.25);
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

double ApacOffshoreCancellationRater::rateLoading(const ApacOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CANCELLATION.LOADING", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCancellationRater::rateLevyForTerm(const ApacOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CANCELLATION.LEVYFORTERM", 1.25);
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

}  // namespace qnm::pricing
