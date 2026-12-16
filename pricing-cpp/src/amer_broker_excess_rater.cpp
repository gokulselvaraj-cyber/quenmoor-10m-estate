// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerExcessRater::AmerBrokerExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker excess");
    }
}

double AmerBrokerExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerExcessRater::baseRate(const AmerBrokerExcessInput& in) const {
    const double rate = lookup("AMER_BROKER_EXCESS.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerBrokerExcessRater::validate(const AmerBrokerExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerBrokerExcessRater::rateLoadingForTerm(const AmerBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCESS.LOADINGFORTERM", 1.10);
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

double AmerBrokerExcessRater::rateSurcharge(const AmerBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCESS.SURCHARGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerExcessRater::rateBrokerageByAge(const AmerBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCESS.BROKERAGEBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerExcessRater::rateCommissionByRoute(const AmerBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCESS.COMMISSIONBYROUTE", 1.00);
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

double AmerBrokerExcessRater::rateLevyForPeril(const AmerBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCESS.LEVYFORPERIL", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerExcessRater::rateDiscountByAge(const AmerBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCESS.DISCOUNTBYAGE", 0.95);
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

double AmerBrokerExcessRater::rateLoadingForPeril(const AmerBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCESS.LOADINGFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerExcessRater::rateDiscount(const AmerBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCESS.DISCOUNT", 1.10);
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

double AmerBrokerExcessRater::rateCommissionByAge(const AmerBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_EXCESS.COMMISSIONBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
