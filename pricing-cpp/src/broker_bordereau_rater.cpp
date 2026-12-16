// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerBordereauRater::BrokerBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker bordereau");
    }
}

double BrokerBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerBordereauRater::baseRate(const BrokerBordereauInput& in) const {
    const double rate = lookup("BROKER_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> BrokerBordereauRater::validate(const BrokerBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double BrokerBordereauRater::rateExcessForPeril(const BrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BORDEREAU.EXCESSFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBordereauRater::rateCommission(const BrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BORDEREAU.COMMISSION", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBordereauRater::rateBrokerageByRoute(const BrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BORDEREAU.BROKERAGEBYROUTE", 0.85);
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

double BrokerBordereauRater::rateExcessByAge(const BrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BORDEREAU.EXCESSBYAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerBordereauRater::rateBrokerageForPeril(const BrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BORDEREAU.BROKERAGEFORPERIL", 0.95);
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

double BrokerBordereauRater::rateDiscountByAge(const BrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BORDEREAU.DISCOUNTBYAGE", 0.85);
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

double BrokerBordereauRater::rateCommissionByAge(const BrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_BORDEREAU.COMMISSIONBYAGE", 1.10);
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

}  // namespace qnm::pricing
