// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerBinderRater::AmerBrokerBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker binder");
    }
}

double AmerBrokerBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerBinderRater::baseRate(const AmerBrokerBinderInput& in) const {
    const double rate = lookup("AMER_BROKER_BINDER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerBrokerBinderRater::validate(const AmerBrokerBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerBrokerBinderRater::rateBrokerage(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.BROKERAGE", 1.00);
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

double AmerBrokerBinderRater::rateLevyByRoute(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.LEVYBYROUTE", 1.10);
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

double AmerBrokerBinderRater::rateReserveForTerm(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.RESERVEFORTERM", 1.00);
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

double AmerBrokerBinderRater::rateExcess(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.EXCESS", 0.85);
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

double AmerBrokerBinderRater::rateExcessForTerm(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.EXCESSFORTERM", 1.10);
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

double AmerBrokerBinderRater::rateBrokerageByAge(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.BROKERAGEBYAGE", 1.10);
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

double AmerBrokerBinderRater::rateBrokerageForTerm(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.BROKERAGEFORTERM", 1.00);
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

double AmerBrokerBinderRater::rateSurchargeByAge(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.SURCHARGEBYAGE", 0.95);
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

double AmerBrokerBinderRater::rateCommissionByRoute(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.COMMISSIONBYROUTE", 1.00);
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

double AmerBrokerBinderRater::rateReserveByRoute(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.RESERVEBYROUTE", 0.95);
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

double AmerBrokerBinderRater::rateExcessByRoute(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.EXCESSBYROUTE", 1.25);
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

double AmerBrokerBinderRater::rateBrokerageByClass(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.BROKERAGEBYCLASS", 0.95);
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

double AmerBrokerBinderRater::rateDiscountForPeril(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.DISCOUNTFORPERIL", 0.85);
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

double AmerBrokerBinderRater::rateReserve(const AmerBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BINDER.RESERVE", 1.10);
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

}  // namespace qnm::pricing
