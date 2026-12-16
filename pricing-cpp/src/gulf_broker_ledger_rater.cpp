// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerLedgerRater::GulfBrokerLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker ledger");
    }
}

double GulfBrokerLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerLedgerRater::baseRate(const GulfBrokerLedgerInput& in) const {
    const double rate = lookup("GULF_BROKER_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfBrokerLedgerRater::validate(const GulfBrokerLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfBrokerLedgerRater::rateSurchargeByClass(const GulfBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LEDGER.SURCHARGEBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerLedgerRater::rateBrokerageByClass(const GulfBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LEDGER.BROKERAGEBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerLedgerRater::rateLoadingForTerm(const GulfBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LEDGER.LOADINGFORTERM", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerLedgerRater::rateDiscountByClass(const GulfBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LEDGER.DISCOUNTBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerLedgerRater::rateReserveForPeril(const GulfBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LEDGER.RESERVEFORPERIL", 0.95);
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

double GulfBrokerLedgerRater::rateExcessByAge(const GulfBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_LEDGER.EXCESSBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
