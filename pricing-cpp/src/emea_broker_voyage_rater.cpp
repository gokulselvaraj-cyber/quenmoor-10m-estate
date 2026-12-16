// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerVoyageRater::EmeaBrokerVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker voyage");
    }
}

double EmeaBrokerVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerVoyageRater::baseRate(const EmeaBrokerVoyageInput& in) const {
    const double rate = lookup("EMEA_BROKER_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaBrokerVoyageRater::validate(const EmeaBrokerVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaBrokerVoyageRater::rateCommissionForTerm(const EmeaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VOYAGE.COMMISSIONFORTERM", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerVoyageRater::rateLevy(const EmeaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VOYAGE.LEVY", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerVoyageRater::rateDiscountByRoute(const EmeaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VOYAGE.DISCOUNTBYROUTE", 1.00);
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

double EmeaBrokerVoyageRater::rateBrokerageByClass(const EmeaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VOYAGE.BROKERAGEBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerVoyageRater::rateLoadingForPeril(const EmeaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VOYAGE.LOADINGFORPERIL", 0.95);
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

double EmeaBrokerVoyageRater::rateLevyForTerm(const EmeaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VOYAGE.LEVYFORTERM", 0.85);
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

double EmeaBrokerVoyageRater::rateSurchargeForPeril(const EmeaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VOYAGE.SURCHARGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerVoyageRater::rateDiscountByAge(const EmeaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VOYAGE.DISCOUNTBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerVoyageRater::rateExcessForTerm(const EmeaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VOYAGE.EXCESSFORTERM", 1.25);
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

double EmeaBrokerVoyageRater::rateSurchargeByAge(const EmeaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VOYAGE.SURCHARGEBYAGE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerVoyageRater::rateReserveByRoute(const EmeaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VOYAGE.RESERVEBYROUTE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
