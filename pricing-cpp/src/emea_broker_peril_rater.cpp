// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerPerilRater::EmeaBrokerPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker peril");
    }
}

double EmeaBrokerPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerPerilRater::baseRate(const EmeaBrokerPerilInput& in) const {
    const double rate = lookup("EMEA_BROKER_PERIL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaBrokerPerilRater::validate(const EmeaBrokerPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaBrokerPerilRater::rateExcessByClass(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.EXCESSBYCLASS", 1.10);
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

double EmeaBrokerPerilRater::rateLoadingByRoute(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.LOADINGBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPerilRater::rateBrokerageByAge(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.BROKERAGEBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPerilRater::rateExcessByRoute(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.EXCESSBYROUTE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPerilRater::rateLevy(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.LEVY", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPerilRater::rateExcessForPeril(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.EXCESSFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPerilRater::rateSurchargeByClass(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.SURCHARGEBYCLASS", 1.00);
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

double EmeaBrokerPerilRater::rateLevyForTerm(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.LEVYFORTERM", 0.95);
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

double EmeaBrokerPerilRater::rateDiscountByClass(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.DISCOUNTBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPerilRater::rateReserveByRoute(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.RESERVEBYROUTE", 0.85);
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

double EmeaBrokerPerilRater::rateCommissionByClass(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.COMMISSIONBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerPerilRater::rateCommissionByRoute(const EmeaBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_PERIL.COMMISSIONBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
