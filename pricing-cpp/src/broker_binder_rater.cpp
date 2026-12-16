// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerBinderRater::BrokerBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker binder");
    }
}

double BrokerBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerBinderRater::baseRate(const BrokerBinderInput& in) const {
    const double rate = lookup("BROKER_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> BrokerBinderRater::validate(const BrokerBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double BrokerBinderRater::rateLevyForPeril(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.LEVYFORPERIL", 1.00);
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

double BrokerBinderRater::rateLevyByAge(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.LEVYBYAGE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBinderRater::rateBrokerageByClass(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.BROKERAGEBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBinderRater::rateLevyByClass(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.LEVYBYCLASS", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBinderRater::rateReserveByRoute(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.RESERVEBYROUTE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBinderRater::rateLevy(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.LEVY", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBinderRater::rateBrokerageForTerm(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.BROKERAGEFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBinderRater::rateSurchargeForTerm(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.SURCHARGEFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBinderRater::rateSurchargeByClass(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.SURCHARGEBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBinderRater::rateExcessByRoute(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.EXCESSBYROUTE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBinderRater::rateSurcharge(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.SURCHARGE", 0.85);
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

double BrokerBinderRater::rateBrokerageForPeril(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.BROKERAGEFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBinderRater::rateDiscountForPeril(const BrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BINDER.DISCOUNTFORPERIL", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
