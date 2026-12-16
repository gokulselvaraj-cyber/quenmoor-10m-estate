// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerTreatyRater::EmeaBrokerTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker treaty");
    }
}

double EmeaBrokerTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerTreatyRater::baseRate(const EmeaBrokerTreatyInput& in) const {
    const double rate = lookup("EMEA_BROKER_TREATY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaBrokerTreatyRater::validate(const EmeaBrokerTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaBrokerTreatyRater::rateLoadingByRoute(const EmeaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TREATY.LOADINGBYROUTE", 0.95);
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

double EmeaBrokerTreatyRater::rateSurchargeByAge(const EmeaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TREATY.SURCHARGEBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTreatyRater::rateReserve(const EmeaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TREATY.RESERVE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTreatyRater::rateSurchargeForPeril(const EmeaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TREATY.SURCHARGEFORPERIL", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTreatyRater::rateLevy(const EmeaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TREATY.LEVY", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTreatyRater::rateBrokerage(const EmeaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TREATY.BROKERAGE", 1.00);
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

double EmeaBrokerTreatyRater::rateExcessForTerm(const EmeaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TREATY.EXCESSFORTERM", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTreatyRater::rateReserveByRoute(const EmeaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TREATY.RESERVEBYROUTE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTreatyRater::rateLevyForTerm(const EmeaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TREATY.LEVYFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerTreatyRater::rateReserveForPeril(const EmeaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_TREATY.RESERVEFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
