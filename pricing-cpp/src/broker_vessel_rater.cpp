// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerVesselRater::BrokerVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker vessel");
    }
}

double BrokerVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerVesselRater::baseRate(const BrokerVesselInput& in) const {
    const double rate = lookup("BROKER_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> BrokerVesselRater::validate(const BrokerVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double BrokerVesselRater::rateBrokerageByAge(const BrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VESSEL.BROKERAGEBYAGE", 0.95);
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

double BrokerVesselRater::rateSurcharge(const BrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VESSEL.SURCHARGE", 1.25);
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

double BrokerVesselRater::rateReserveByRoute(const BrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VESSEL.RESERVEBYROUTE", 1.10);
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

double BrokerVesselRater::rateReserveForPeril(const BrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VESSEL.RESERVEFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerVesselRater::rateSurchargeForPeril(const BrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VESSEL.SURCHARGEFORPERIL", 0.85);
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

double BrokerVesselRater::rateExcessByAge(const BrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VESSEL.EXCESSBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerVesselRater::rateLevyByAge(const BrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VESSEL.LEVYBYAGE", 1.25);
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

double BrokerVesselRater::rateDiscountForTerm(const BrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VESSEL.DISCOUNTFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerVesselRater::rateExcessByClass(const BrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VESSEL.EXCESSBYCLASS", 1.00);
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

}  // namespace qnm::pricing
