// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetReconciliationRater::NordicFleetReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet reconciliation");
    }
}

double NordicFleetReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetReconciliationRater::baseRate(const NordicFleetReconciliationInput& in) const {
    const double rate = lookup("NORDIC_FLEET_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicFleetReconciliationRater::validate(const NordicFleetReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double NordicFleetReconciliationRater::rateBrokerage(const NordicFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECONCILIATION.BROKERAGE", 0.95);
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

double NordicFleetReconciliationRater::rateExcessForPeril(const NordicFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECONCILIATION.EXCESSFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReconciliationRater::rateLoadingForTerm(const NordicFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECONCILIATION.LOADINGFORTERM", 1.10);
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

double NordicFleetReconciliationRater::rateBrokerageByRoute(const NordicFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECONCILIATION.BROKERAGEBYROUTE", 0.95);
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

double NordicFleetReconciliationRater::rateExcessByRoute(const NordicFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECONCILIATION.EXCESSBYROUTE", 0.95);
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

double NordicFleetReconciliationRater::rateBrokerageForTerm(const NordicFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECONCILIATION.BROKERAGEFORTERM", 1.25);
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

double NordicFleetReconciliationRater::rateLoadingByAge(const NordicFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECONCILIATION.LOADINGBYAGE", 1.00);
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

double NordicFleetReconciliationRater::rateLoadingForPeril(const NordicFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECONCILIATION.LOADINGFORPERIL", 1.25);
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

double NordicFleetReconciliationRater::rateLevy(const NordicFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RECONCILIATION.LEVY", 0.95);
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

}  // namespace qnm::pricing
