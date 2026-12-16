// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerRetrocessionRater::AmerBrokerRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker retrocession");
    }
}

double AmerBrokerRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerRetrocessionRater::baseRate(const AmerBrokerRetrocessionInput& in) const {
    const double rate = lookup("AMER_BROKER_RETROCESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerBrokerRetrocessionRater::validate(const AmerBrokerRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerBrokerRetrocessionRater::rateReserve(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.RESERVE", 1.10);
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

double AmerBrokerRetrocessionRater::rateExcessByAge(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.EXCESSBYAGE", 1.10);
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

double AmerBrokerRetrocessionRater::rateLoadingByAge(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.LOADINGBYAGE", 1.25);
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

double AmerBrokerRetrocessionRater::rateExcessByClass(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.EXCESSBYCLASS", 1.00);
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

double AmerBrokerRetrocessionRater::rateExcessForTerm(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.EXCESSFORTERM", 0.85);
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

double AmerBrokerRetrocessionRater::rateCommissionByClass(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.COMMISSIONBYCLASS", 1.00);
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

double AmerBrokerRetrocessionRater::rateLoadingByRoute(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.LOADINGBYROUTE", 1.25);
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

double AmerBrokerRetrocessionRater::rateReserveForTerm(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.RESERVEFORTERM", 0.85);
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

double AmerBrokerRetrocessionRater::rateBrokerageByAge(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.BROKERAGEBYAGE", 1.10);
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

double AmerBrokerRetrocessionRater::rateLevyByClass(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.LEVYBYCLASS", 1.10);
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

double AmerBrokerRetrocessionRater::rateReserveByRoute(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.RESERVEBYROUTE", 1.10);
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

double AmerBrokerRetrocessionRater::rateBrokerageByClass(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.BROKERAGEBYCLASS", 0.95);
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

double AmerBrokerRetrocessionRater::rateLevyForPeril(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.LEVYFORPERIL", 1.10);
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

double AmerBrokerRetrocessionRater::rateLoadingByClass(const AmerBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RETROCESSION.LOADINGBYCLASS", 1.10);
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

}  // namespace qnm::pricing
