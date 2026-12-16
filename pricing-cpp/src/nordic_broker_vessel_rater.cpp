// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerVesselRater::NordicBrokerVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker vessel");
    }
}

double NordicBrokerVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerVesselRater::baseRate(const NordicBrokerVesselInput& in) const {
    const double rate = lookup("NORDIC_BROKER_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicBrokerVesselRater::validate(const NordicBrokerVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicBrokerVesselRater::rateDiscountByAge(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.DISCOUNTBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerVesselRater::rateExcessForPeril(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.EXCESSFORPERIL", 1.00);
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

double NordicBrokerVesselRater::rateLoadingByAge(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.LOADINGBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerVesselRater::rateSurchargeForTerm(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.SURCHARGEFORTERM", 1.00);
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

double NordicBrokerVesselRater::rateReserveForPeril(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.RESERVEFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerVesselRater::rateLevyByAge(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.LEVYBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerVesselRater::rateSurchargeForPeril(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.SURCHARGEFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerVesselRater::rateSurchargeByRoute(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.SURCHARGEBYROUTE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerVesselRater::rateLevyForTerm(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.LEVYFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerVesselRater::rateCommissionByAge(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.COMMISSIONBYAGE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerVesselRater::rateLevyByRoute(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.LEVYBYROUTE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerVesselRater::rateCommissionForTerm(const NordicBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_VESSEL.COMMISSIONFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
