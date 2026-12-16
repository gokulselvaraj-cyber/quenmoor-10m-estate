// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineCarrierRater::EmeaMarineCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine carrier");
    }
}

double EmeaMarineCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineCarrierRater::baseRate(const EmeaMarineCarrierInput& in) const {
    const double rate = lookup("EMEA_MARINE_CARRIER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaMarineCarrierRater::validate(const EmeaMarineCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaMarineCarrierRater::rateBrokerageByClass(const EmeaMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CARRIER.BROKERAGEBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCarrierRater::rateReserveByRoute(const EmeaMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CARRIER.RESERVEBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCarrierRater::rateLevyByClass(const EmeaMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CARRIER.LEVYBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCarrierRater::rateExcessForPeril(const EmeaMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CARRIER.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCarrierRater::rateSurcharge(const EmeaMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CARRIER.SURCHARGE", 1.10);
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

double EmeaMarineCarrierRater::rateLoadingByClass(const EmeaMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CARRIER.LOADINGBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCarrierRater::rateBrokerageForPeril(const EmeaMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CARRIER.BROKERAGEFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCarrierRater::rateLevyForTerm(const EmeaMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CARRIER.LEVYFORTERM", 1.25);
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

double EmeaMarineCarrierRater::rateCommissionForPeril(const EmeaMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CARRIER.COMMISSIONFORPERIL", 1.25);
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

double EmeaMarineCarrierRater::rateSurchargeForPeril(const EmeaMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_CARRIER.SURCHARGEFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
