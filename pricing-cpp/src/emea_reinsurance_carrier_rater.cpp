// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceCarrierRater::EmeaReinsuranceCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance carrier");
    }
}

double EmeaReinsuranceCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceCarrierRater::baseRate(const EmeaReinsuranceCarrierInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_CARRIER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceCarrierRater::validate(const EmeaReinsuranceCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaReinsuranceCarrierRater::rateDiscountForPeril(const EmeaReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CARRIER.DISCOUNTFORPERIL", 1.10);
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

double EmeaReinsuranceCarrierRater::rateBrokerageByAge(const EmeaReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CARRIER.BROKERAGEBYAGE", 0.95);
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

double EmeaReinsuranceCarrierRater::rateDiscountByAge(const EmeaReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CARRIER.DISCOUNTBYAGE", 1.25);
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

double EmeaReinsuranceCarrierRater::rateReserveByRoute(const EmeaReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CARRIER.RESERVEBYROUTE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCarrierRater::rateReserveForPeril(const EmeaReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CARRIER.RESERVEFORPERIL", 0.95);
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

double EmeaReinsuranceCarrierRater::rateSurcharge(const EmeaReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CARRIER.SURCHARGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCarrierRater::rateSurchargeForTerm(const EmeaReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CARRIER.SURCHARGEFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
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
