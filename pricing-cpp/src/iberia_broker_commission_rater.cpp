// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerCommissionRater::IberiaBrokerCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker commission");
    }
}

double IberiaBrokerCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerCommissionRater::baseRate(const IberiaBrokerCommissionInput& in) const {
    const double rate = lookup("IBERIA_BROKER_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaBrokerCommissionRater::validate(const IberiaBrokerCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaBrokerCommissionRater::rateDiscountByAge(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.DISCOUNTBYAGE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCommissionRater::rateExcessByAge(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.EXCESSBYAGE", 0.95);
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

double IberiaBrokerCommissionRater::rateCommissionByRoute(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.COMMISSIONBYROUTE", 0.95);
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

double IberiaBrokerCommissionRater::rateReserve(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.RESERVE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCommissionRater::rateExcessForTerm(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.EXCESSFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCommissionRater::rateLoadingByClass(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.LOADINGBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCommissionRater::rateDiscountByRoute(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.DISCOUNTBYROUTE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCommissionRater::rateBrokerageForPeril(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.BROKERAGEFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCommissionRater::rateExcessByRoute(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.EXCESSBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCommissionRater::rateReserveForTerm(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.RESERVEFORTERM", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCommissionRater::rateLevyForPeril(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.LEVYFORPERIL", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCommissionRater::rateBrokerageByAge(const IberiaBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_COMMISSION.BROKERAGEBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
