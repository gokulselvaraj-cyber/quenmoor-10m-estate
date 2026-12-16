// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitTreatyRater::EmeaTransitTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit treaty");
    }
}

double EmeaTransitTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitTreatyRater::baseRate(const EmeaTransitTreatyInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaTransitTreatyRater::validate(const EmeaTransitTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaTransitTreatyRater::rateCommissionByClass(const EmeaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TREATY.COMMISSIONBYCLASS", 0.95);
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

double EmeaTransitTreatyRater::rateExcessForPeril(const EmeaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TREATY.EXCESSFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitTreatyRater::rateExcessByClass(const EmeaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TREATY.EXCESSBYCLASS", 1.00);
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

double EmeaTransitTreatyRater::rateExcessByAge(const EmeaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TREATY.EXCESSBYAGE", 0.95);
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

double EmeaTransitTreatyRater::rateLoadingForTerm(const EmeaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TREATY.LOADINGFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitTreatyRater::rateCommission(const EmeaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TREATY.COMMISSION", 1.00);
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

double EmeaTransitTreatyRater::rateLoadingByRoute(const EmeaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TREATY.LOADINGBYROUTE", 1.25);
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

double EmeaTransitTreatyRater::rateBrokerageByAge(const EmeaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TREATY.BROKERAGEBYAGE", 1.25);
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

double EmeaTransitTreatyRater::rateSurchargeForTerm(const EmeaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TREATY.SURCHARGEFORTERM", 1.00);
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

double EmeaTransitTreatyRater::rateBrokerageByClass(const EmeaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TREATY.BROKERAGEBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitTreatyRater::rateDiscount(const EmeaTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TREATY.DISCOUNT", 1.00);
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

}  // namespace qnm::pricing
