// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerContainerRater::EmeaBrokerContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker container");
    }
}

double EmeaBrokerContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerContainerRater::baseRate(const EmeaBrokerContainerInput& in) const {
    const double rate = lookup("EMEA_BROKER_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaBrokerContainerRater::validate(const EmeaBrokerContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaBrokerContainerRater::rateDiscountByRoute(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.DISCOUNTBYROUTE", 1.00);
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

double EmeaBrokerContainerRater::rateSurchargeForTerm(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.SURCHARGEFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerContainerRater::rateBrokerageForTerm(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.BROKERAGEFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerContainerRater::rateLevyForTerm(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.LEVYFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerContainerRater::rateCommissionForPeril(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.COMMISSIONFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerContainerRater::rateCommissionByRoute(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.COMMISSIONBYROUTE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerContainerRater::rateBrokerageForPeril(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.BROKERAGEFORPERIL", 1.10);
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

double EmeaBrokerContainerRater::rateReserveForPeril(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.RESERVEFORPERIL", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerContainerRater::rateLoadingForTerm(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.LOADINGFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerContainerRater::rateBrokerageByClass(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.BROKERAGEBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerContainerRater::rateReserveForTerm(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.RESERVEFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerContainerRater::rateExcessForTerm(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.EXCESSFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerContainerRater::rateDiscountByAge(const EmeaBrokerContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CONTAINER.DISCOUNTBYAGE", 0.85);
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

}  // namespace qnm::pricing
