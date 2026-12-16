// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerEndorsementRater::NordicBrokerEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker endorsement");
    }
}

double NordicBrokerEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerEndorsementRater::baseRate(const NordicBrokerEndorsementInput& in) const {
    const double rate = lookup("NORDIC_BROKER_ENDORSEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicBrokerEndorsementRater::validate(const NordicBrokerEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicBrokerEndorsementRater::rateReserveByRoute(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.RESERVEBYROUTE", 1.25);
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

double NordicBrokerEndorsementRater::rateBrokerageByClass(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.BROKERAGEBYCLASS", 0.85);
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

double NordicBrokerEndorsementRater::rateReserveForTerm(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.RESERVEFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerEndorsementRater::rateSurchargeByClass(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.SURCHARGEBYCLASS", 0.95);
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

double NordicBrokerEndorsementRater::rateSurchargeForTerm(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.SURCHARGEFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerEndorsementRater::rateDiscountByRoute(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.DISCOUNTBYROUTE", 1.10);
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

double NordicBrokerEndorsementRater::rateLevyByClass(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.LEVYBYCLASS", 0.95);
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

double NordicBrokerEndorsementRater::rateReserve(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.RESERVE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerEndorsementRater::rateBrokerageByAge(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.BROKERAGEBYAGE", 1.25);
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

double NordicBrokerEndorsementRater::rateSurchargeByAge(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.SURCHARGEBYAGE", 1.10);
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

double NordicBrokerEndorsementRater::rateExcessForTerm(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.EXCESSFORTERM", 1.25);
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

double NordicBrokerEndorsementRater::rateBrokerage(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.BROKERAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerEndorsementRater::rateReserveByAge(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.RESERVEBYAGE", 1.00);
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

double NordicBrokerEndorsementRater::rateLevy(const NordicBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ENDORSEMENT.LEVY", 1.00);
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

}  // namespace qnm::pricing
