// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetRetrocessionRater::IberiaFleetRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet retrocession");
    }
}

double IberiaFleetRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetRetrocessionRater::baseRate(const IberiaFleetRetrocessionInput& in) const {
    const double rate = lookup("IBERIA_FLEET_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaFleetRetrocessionRater::validate(const IberiaFleetRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaFleetRetrocessionRater::rateBrokerageForTerm(const IberiaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RETROCESSION.BROKERAGEFORTERM", 1.25);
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

double IberiaFleetRetrocessionRater::rateSurchargeForPeril(const IberiaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RETROCESSION.SURCHARGEFORPERIL", 1.10);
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

double IberiaFleetRetrocessionRater::rateLoadingByRoute(const IberiaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RETROCESSION.LOADINGBYROUTE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRetrocessionRater::rateBrokerage(const IberiaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RETROCESSION.BROKERAGE", 1.25);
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

double IberiaFleetRetrocessionRater::rateCommissionByRoute(const IberiaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RETROCESSION.COMMISSIONBYROUTE", 1.10);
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

double IberiaFleetRetrocessionRater::rateSurchargeForTerm(const IberiaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RETROCESSION.SURCHARGEFORTERM", 0.85);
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

double IberiaFleetRetrocessionRater::rateDiscountForPeril(const IberiaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RETROCESSION.DISCOUNTFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRetrocessionRater::rateLoading(const IberiaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_RETROCESSION.LOADING", 1.25);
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

}  // namespace qnm::pricing
