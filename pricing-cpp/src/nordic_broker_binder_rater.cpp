// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerBinderRater::NordicBrokerBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker binder");
    }
}

double NordicBrokerBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerBinderRater::baseRate(const NordicBrokerBinderInput& in) const {
    const double rate = lookup("NORDIC_BROKER_BINDER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicBrokerBinderRater::validate(const NordicBrokerBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicBrokerBinderRater::rateDiscount(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.DISCOUNT", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerBinderRater::rateLoadingByAge(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.LOADINGBYAGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerBinderRater::rateReserveByAge(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.RESERVEBYAGE", 0.95);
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

double NordicBrokerBinderRater::rateLevyByClass(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.LEVYBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerBinderRater::rateLoadingByClass(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.LOADINGBYCLASS", 0.85);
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

double NordicBrokerBinderRater::rateExcessByRoute(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.EXCESSBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerBinderRater::rateSurchargeForPeril(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.SURCHARGEFORPERIL", 1.10);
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

double NordicBrokerBinderRater::rateExcess(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.EXCESS", 1.00);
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

double NordicBrokerBinderRater::rateLevyForPeril(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.LEVYFORPERIL", 0.85);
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

double NordicBrokerBinderRater::rateCommissionByClass(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.COMMISSIONBYCLASS", 0.85);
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

double NordicBrokerBinderRater::rateExcessForPeril(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerBinderRater::rateBrokerageByRoute(const NordicBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_BINDER.BROKERAGEBYROUTE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
