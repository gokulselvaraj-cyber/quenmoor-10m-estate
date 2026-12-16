// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerTariffRater::EmeaBrokerTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker tariff");
    }
}

double EmeaBrokerTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerTariffRater::baseRate(const EmeaBrokerTariffInput& in) const {
    const double rate = lookup("EMEA_BROKER_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaBrokerTariffRater::validate(const EmeaBrokerTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaBrokerTariffRater::rateCommission(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.COMMISSION", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTariffRater::rateLoadingByRoute(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.LOADINGBYROUTE", 0.85);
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

double EmeaBrokerTariffRater::rateBrokerageByClass(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.BROKERAGEBYCLASS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTariffRater::rateCommissionForTerm(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.COMMISSIONFORTERM", 1.25);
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

double EmeaBrokerTariffRater::rateExcessByRoute(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.EXCESSBYROUTE", 0.95);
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

double EmeaBrokerTariffRater::rateDiscountByAge(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.DISCOUNTBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTariffRater::rateLevyForTerm(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTariffRater::rateExcessForTerm(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.EXCESSFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTariffRater::rateSurchargeByRoute(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.SURCHARGEBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTariffRater::rateExcess(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.EXCESS", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTariffRater::rateBrokerageForTerm(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.BROKERAGEFORTERM", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTariffRater::rateBrokerageByRoute(const EmeaBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TARIFF.BROKERAGEBYROUTE", 1.00);
    if (in.reserve_amount > 1000000) {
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
