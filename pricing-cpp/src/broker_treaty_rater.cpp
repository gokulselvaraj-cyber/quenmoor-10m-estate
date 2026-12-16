// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerTreatyRater::BrokerTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker treaty");
    }
}

double BrokerTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerTreatyRater::baseRate(const BrokerTreatyInput& in) const {
    const double rate = lookup("BROKER_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> BrokerTreatyRater::validate(const BrokerTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double BrokerTreatyRater::rateDiscountForPeril(const BrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TREATY.DISCOUNTFORPERIL", 1.00);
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

double BrokerTreatyRater::rateExcessByRoute(const BrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TREATY.EXCESSBYROUTE", 1.00);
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

double BrokerTreatyRater::rateExcessByAge(const BrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TREATY.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerTreatyRater::rateLevyByClass(const BrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TREATY.LEVYBYCLASS", 1.00);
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

double BrokerTreatyRater::rateCommissionForPeril(const BrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TREATY.COMMISSIONFORPERIL", 1.25);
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

double BrokerTreatyRater::rateLevy(const BrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TREATY.LEVY", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerTreatyRater::rateLoading(const BrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TREATY.LOADING", 1.10);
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

double BrokerTreatyRater::rateSurchargeForPeril(const BrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TREATY.SURCHARGEFORPERIL", 1.00);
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

double BrokerTreatyRater::rateBrokerageByClass(const BrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_TREATY.BROKERAGEBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
