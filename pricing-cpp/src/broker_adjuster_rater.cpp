// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerAdjusterRater::BrokerAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker adjuster");
    }
}

double BrokerAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerAdjusterRater::baseRate(const BrokerAdjusterInput& in) const {
    const double rate = lookup("BROKER_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> BrokerAdjusterRater::validate(const BrokerAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double BrokerAdjusterRater::rateLoadingByAge(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.LOADINGBYAGE", 0.85);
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

double BrokerAdjusterRater::rateCommission(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.COMMISSION", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAdjusterRater::rateExcess(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.EXCESS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAdjusterRater::rateBrokerageByAge(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.BROKERAGEBYAGE", 1.25);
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

double BrokerAdjusterRater::rateExcessByAge(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.EXCESSBYAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAdjusterRater::rateReserve(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.RESERVE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAdjusterRater::rateSurcharge(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.SURCHARGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAdjusterRater::rateLevy(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.LEVY", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAdjusterRater::rateBrokerageByRoute(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.BROKERAGEBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAdjusterRater::rateSurchargeByRoute(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.SURCHARGEBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAdjusterRater::rateLoadingByRoute(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.LOADINGBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAdjusterRater::rateReserveForTerm(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.RESERVEFORTERM", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAdjusterRater::rateCommissionByAge(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.COMMISSIONBYAGE", 1.25);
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

double BrokerAdjusterRater::rateReserveByAge(const BrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ADJUSTER.RESERVEBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
