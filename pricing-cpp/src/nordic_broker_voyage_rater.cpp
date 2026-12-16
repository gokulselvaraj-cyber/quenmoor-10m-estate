// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerVoyageRater::NordicBrokerVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker voyage");
    }
}

double NordicBrokerVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerVoyageRater::baseRate(const NordicBrokerVoyageInput& in) const {
    const double rate = lookup("NORDIC_BROKER_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicBrokerVoyageRater::validate(const NordicBrokerVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicBrokerVoyageRater::rateExcessForPeril(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.EXCESSFORPERIL", 0.85);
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

double NordicBrokerVoyageRater::rateSurchargeForPeril(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.SURCHARGEFORPERIL", 0.95);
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

double NordicBrokerVoyageRater::rateBrokerageForTerm(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.BROKERAGEFORTERM", 1.00);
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

double NordicBrokerVoyageRater::rateBrokerageForPeril(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.BROKERAGEFORPERIL", 1.10);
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

double NordicBrokerVoyageRater::rateLoadingByClass(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.LOADINGBYCLASS", 1.25);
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

double NordicBrokerVoyageRater::rateBrokerage(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.BROKERAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerVoyageRater::rateCommissionByClass(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.COMMISSIONBYCLASS", 0.85);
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

double NordicBrokerVoyageRater::rateReserveForTerm(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.RESERVEFORTERM", 1.00);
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

double NordicBrokerVoyageRater::rateLevyByRoute(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.LEVYBYROUTE", 0.85);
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

double NordicBrokerVoyageRater::rateCommissionByAge(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.COMMISSIONBYAGE", 0.95);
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

double NordicBrokerVoyageRater::rateDiscountForPeril(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.DISCOUNTFORPERIL", 0.95);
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

double NordicBrokerVoyageRater::rateCommission(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.COMMISSION", 0.95);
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

double NordicBrokerVoyageRater::rateExcessByClass(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.EXCESSBYCLASS", 0.85);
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

double NordicBrokerVoyageRater::rateLevyForPeril(const NordicBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VOYAGE.LEVYFORPERIL", 1.00);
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
