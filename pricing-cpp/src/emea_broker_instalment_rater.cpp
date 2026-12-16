// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerInstalmentRater::EmeaBrokerInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker instalment");
    }
}

double EmeaBrokerInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerInstalmentRater::baseRate(const EmeaBrokerInstalmentInput& in) const {
    const double rate = lookup("EMEA_BROKER_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaBrokerInstalmentRater::validate(const EmeaBrokerInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaBrokerInstalmentRater::rateLevyByClass(const EmeaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INSTALMENT.LEVYBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerInstalmentRater::rateCommissionForPeril(const EmeaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INSTALMENT.COMMISSIONFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerInstalmentRater::rateReserveByClass(const EmeaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INSTALMENT.RESERVEBYCLASS", 1.00);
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

double EmeaBrokerInstalmentRater::rateBrokerageByRoute(const EmeaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INSTALMENT.BROKERAGEBYROUTE", 1.00);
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

double EmeaBrokerInstalmentRater::rateExcessByAge(const EmeaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INSTALMENT.EXCESSBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerInstalmentRater::rateCommissionForTerm(const EmeaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INSTALMENT.COMMISSIONFORTERM", 1.00);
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

double EmeaBrokerInstalmentRater::rateReserveByRoute(const EmeaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INSTALMENT.RESERVEBYROUTE", 1.00);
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

double EmeaBrokerInstalmentRater::rateExcess(const EmeaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INSTALMENT.EXCESS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerInstalmentRater::rateCommissionByAge(const EmeaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INSTALMENT.COMMISSIONBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerInstalmentRater::rateReserve(const EmeaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INSTALMENT.RESERVE", 0.85);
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

}  // namespace qnm::pricing
