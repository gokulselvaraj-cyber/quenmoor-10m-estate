// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerRetrocessionRater::NordicBrokerRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker retrocession");
    }
}

double NordicBrokerRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerRetrocessionRater::baseRate(const NordicBrokerRetrocessionInput& in) const {
    const double rate = lookup("NORDIC_BROKER_RETROCESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicBrokerRetrocessionRater::validate(const NordicBrokerRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicBrokerRetrocessionRater::rateReserveByRoute(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.RESERVEBYROUTE", 1.00);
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

double NordicBrokerRetrocessionRater::rateBrokerageByAge(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.BROKERAGEBYAGE", 0.95);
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

double NordicBrokerRetrocessionRater::rateExcessByClass(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.EXCESSBYCLASS", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRetrocessionRater::rateExcess(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.EXCESS", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRetrocessionRater::rateReserveForPeril(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.RESERVEFORPERIL", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRetrocessionRater::rateLevyForTerm(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.LEVYFORTERM", 0.85);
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

double NordicBrokerRetrocessionRater::rateLoadingByRoute(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.LOADINGBYROUTE", 0.85);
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

double NordicBrokerRetrocessionRater::rateDiscountByClass(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.DISCOUNTBYCLASS", 1.10);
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

double NordicBrokerRetrocessionRater::rateSurchargeByClass(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRetrocessionRater::rateDiscountByAge(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.DISCOUNTBYAGE", 0.95);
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

double NordicBrokerRetrocessionRater::rateSurchargeByAge(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.SURCHARGEBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRetrocessionRater::rateCommissionForPeril(const NordicBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_RETROCESSION.COMMISSIONFORPERIL", 0.95);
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

}  // namespace qnm::pricing
