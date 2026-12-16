// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerLedgerRater::NordicBrokerLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker ledger");
    }
}

double NordicBrokerLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerLedgerRater::baseRate(const NordicBrokerLedgerInput& in) const {
    const double rate = lookup("NORDIC_BROKER_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicBrokerLedgerRater::validate(const NordicBrokerLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicBrokerLedgerRater::rateBrokerageByClass(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.BROKERAGEBYCLASS", 1.10);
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

double NordicBrokerLedgerRater::rateExcessForPeril(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.EXCESSFORPERIL", 0.85);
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

double NordicBrokerLedgerRater::rateDiscountByAge(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.DISCOUNTBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerLedgerRater::rateDiscountByClass(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.DISCOUNTBYCLASS", 1.10);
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

double NordicBrokerLedgerRater::rateCommissionForPeril(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.COMMISSIONFORPERIL", 0.95);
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

double NordicBrokerLedgerRater::rateDiscount(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.DISCOUNT", 1.25);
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

double NordicBrokerLedgerRater::rateSurchargeByAge(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.SURCHARGEBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerLedgerRater::rateLevyByClass(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.LEVYBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerLedgerRater::rateLevyByAge(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.LEVYBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerLedgerRater::rateLoadingByClass(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.LOADINGBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerLedgerRater::rateSurchargeByRoute(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.SURCHARGEBYROUTE", 1.00);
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

double NordicBrokerLedgerRater::rateSurchargeForTerm(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.SURCHARGEFORTERM", 1.00);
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

double NordicBrokerLedgerRater::rateExcessByRoute(const NordicBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_LEDGER.EXCESSBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
