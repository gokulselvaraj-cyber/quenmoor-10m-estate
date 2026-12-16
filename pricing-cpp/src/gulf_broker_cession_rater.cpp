// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerCessionRater::GulfBrokerCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker cession");
    }
}

double GulfBrokerCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerCessionRater::baseRate(const GulfBrokerCessionInput& in) const {
    const double rate = lookup("GULF_BROKER_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfBrokerCessionRater::validate(const GulfBrokerCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfBrokerCessionRater::rateLoadingByClass(const GulfBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CESSION.LOADINGBYCLASS", 0.85);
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

double GulfBrokerCessionRater::rateLoadingForPeril(const GulfBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CESSION.LOADINGFORPERIL", 1.10);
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

double GulfBrokerCessionRater::rateDiscountByClass(const GulfBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CESSION.DISCOUNTBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCessionRater::rateCommission(const GulfBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CESSION.COMMISSION", 0.85);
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

double GulfBrokerCessionRater::rateLoadingByRoute(const GulfBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CESSION.LOADINGBYROUTE", 0.85);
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

double GulfBrokerCessionRater::rateSurchargeByClass(const GulfBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CESSION.SURCHARGEBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCessionRater::rateLevyByClass(const GulfBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CESSION.LEVYBYCLASS", 1.10);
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

double GulfBrokerCessionRater::rateReserveForPeril(const GulfBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CESSION.RESERVEFORPERIL", 1.00);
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

double GulfBrokerCessionRater::rateLevy(const GulfBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CESSION.LEVY", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerCessionRater::rateExcessByAge(const GulfBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_CESSION.EXCESSBYAGE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
