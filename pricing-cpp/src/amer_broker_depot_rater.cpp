// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerDepotRater::AmerBrokerDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker depot");
    }
}

double AmerBrokerDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerDepotRater::baseRate(const AmerBrokerDepotInput& in) const {
    const double rate = lookup("AMER_BROKER_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerBrokerDepotRater::validate(const AmerBrokerDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerBrokerDepotRater::rateCommissionByClass(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.COMMISSIONBYCLASS", 0.95);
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

double AmerBrokerDepotRater::rateReserveByAge(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.RESERVEBYAGE", 1.00);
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

double AmerBrokerDepotRater::rateReserve(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.RESERVE", 0.95);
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

double AmerBrokerDepotRater::rateReserveByClass(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.RESERVEBYCLASS", 1.10);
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

double AmerBrokerDepotRater::rateDiscount(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.DISCOUNT", 1.10);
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

double AmerBrokerDepotRater::rateBrokerageByClass(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.BROKERAGEBYCLASS", 0.95);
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

double AmerBrokerDepotRater::rateDiscountForPeril(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.DISCOUNTFORPERIL", 1.10);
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

double AmerBrokerDepotRater::rateSurchargeForTerm(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.SURCHARGEFORTERM", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerDepotRater::rateLevyForTerm(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.LEVYFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerDepotRater::rateReserveForPeril(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.RESERVEFORPERIL", 0.85);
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

double AmerBrokerDepotRater::rateLevyByClass(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.LEVYBYCLASS", 0.85);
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

double AmerBrokerDepotRater::rateSurchargeByRoute(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.SURCHARGEBYROUTE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerDepotRater::rateLoadingByClass(const AmerBrokerDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DEPOT.LOADINGBYCLASS", 0.85);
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

}  // namespace qnm::pricing
