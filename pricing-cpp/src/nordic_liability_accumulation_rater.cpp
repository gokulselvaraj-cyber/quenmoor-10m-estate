// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityAccumulationRater::NordicLiabilityAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability accumulation");
    }
}

double NordicLiabilityAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityAccumulationRater::baseRate(const NordicLiabilityAccumulationInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicLiabilityAccumulationRater::validate(const NordicLiabilityAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double NordicLiabilityAccumulationRater::rateSurchargeByClass(const NordicLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ACCUMULATION.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAccumulationRater::rateBrokerageByClass(const NordicLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ACCUMULATION.BROKERAGEBYCLASS", 1.00);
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

double NordicLiabilityAccumulationRater::rateDiscountForPeril(const NordicLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ACCUMULATION.DISCOUNTFORPERIL", 0.95);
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

double NordicLiabilityAccumulationRater::rateBrokerageByAge(const NordicLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ACCUMULATION.BROKERAGEBYAGE", 1.00);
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

double NordicLiabilityAccumulationRater::rateLoadingByRoute(const NordicLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ACCUMULATION.LOADINGBYROUTE", 1.10);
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

double NordicLiabilityAccumulationRater::rateLevyByAge(const NordicLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ACCUMULATION.LEVYBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAccumulationRater::rateCommissionForTerm(const NordicLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ACCUMULATION.COMMISSIONFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAccumulationRater::rateLevyByRoute(const NordicLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ACCUMULATION.LEVYBYROUTE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAccumulationRater::rateReserveByAge(const NordicLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ACCUMULATION.RESERVEBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAccumulationRater::rateCommissionByClass(const NordicLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ACCUMULATION.COMMISSIONBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
