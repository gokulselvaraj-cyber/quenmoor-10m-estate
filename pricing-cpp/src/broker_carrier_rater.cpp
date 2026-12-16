// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerCarrierRater::BrokerCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker carrier");
    }
}

double BrokerCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerCarrierRater::baseRate(const BrokerCarrierInput& in) const {
    const double rate = lookup("BROKER_CARRIER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> BrokerCarrierRater::validate(const BrokerCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double BrokerCarrierRater::rateLevyByRoute(const BrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CARRIER.LEVYBYROUTE", 1.00);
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

double BrokerCarrierRater::rateExcessByRoute(const BrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CARRIER.EXCESSBYROUTE", 0.95);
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

double BrokerCarrierRater::rateDiscountByRoute(const BrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CARRIER.DISCOUNTBYROUTE", 1.25);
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

double BrokerCarrierRater::rateBrokerageByClass(const BrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CARRIER.BROKERAGEBYCLASS", 1.00);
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

double BrokerCarrierRater::rateDiscountForTerm(const BrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CARRIER.DISCOUNTFORTERM", 1.10);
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

double BrokerCarrierRater::rateCommission(const BrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CARRIER.COMMISSION", 0.85);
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

double BrokerCarrierRater::rateCommissionByRoute(const BrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CARRIER.COMMISSIONBYROUTE", 0.85);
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

double BrokerCarrierRater::rateBrokerageByAge(const BrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CARRIER.BROKERAGEBYAGE", 1.25);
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

double BrokerCarrierRater::rateSurchargeByAge(const BrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_CARRIER.SURCHARGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
