// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerContainerRater::ApacBrokerContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker container");
    }
}

double ApacBrokerContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerContainerRater::baseRate(const ApacBrokerContainerInput& in) const {
    const double rate = lookup("APAC_BROKER_CONTAINER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacBrokerContainerRater::validate(const ApacBrokerContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacBrokerContainerRater::rateCommissionForTerm(const ApacBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONTAINER.COMMISSIONFORTERM", 1.00);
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

double ApacBrokerContainerRater::rateLoading(const ApacBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONTAINER.LOADING", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerContainerRater::rateLevy(const ApacBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONTAINER.LEVY", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerContainerRater::rateBrokerageByRoute(const ApacBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONTAINER.BROKERAGEBYROUTE", 1.25);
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

double ApacBrokerContainerRater::rateExcessByAge(const ApacBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONTAINER.EXCESSBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerContainerRater::rateSurchargeByRoute(const ApacBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONTAINER.SURCHARGEBYROUTE", 0.85);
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

double ApacBrokerContainerRater::rateBrokerageByClass(const ApacBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONTAINER.BROKERAGEBYCLASS", 1.10);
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

double ApacBrokerContainerRater::rateLoadingByClass(const ApacBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONTAINER.LOADINGBYCLASS", 0.85);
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

double ApacBrokerContainerRater::rateDiscount(const ApacBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONTAINER.DISCOUNT", 1.10);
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

double ApacBrokerContainerRater::rateBrokerageByAge(const ApacBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONTAINER.BROKERAGEBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerContainerRater::rateReserveForTerm(const ApacBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CONTAINER.RESERVEFORTERM", 0.85);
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
