// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerLedgerRater::EmeaBrokerLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker ledger");
    }
}

double EmeaBrokerLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerLedgerRater::baseRate(const EmeaBrokerLedgerInput& in) const {
    const double rate = lookup("EMEA_BROKER_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaBrokerLedgerRater::validate(const EmeaBrokerLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaBrokerLedgerRater::rateReserveByRoute(const EmeaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LEDGER.RESERVEBYROUTE", 1.25);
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

double EmeaBrokerLedgerRater::rateReserveByClass(const EmeaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LEDGER.RESERVEBYCLASS", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLedgerRater::rateLoading(const EmeaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LEDGER.LOADING", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLedgerRater::rateDiscountByRoute(const EmeaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LEDGER.DISCOUNTBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLedgerRater::rateExcessForPeril(const EmeaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LEDGER.EXCESSFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLedgerRater::rateSurchargeForPeril(const EmeaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LEDGER.SURCHARGEFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLedgerRater::rateLevyByRoute(const EmeaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LEDGER.LEVYBYROUTE", 0.95);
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

double EmeaBrokerLedgerRater::rateSurchargeByRoute(const EmeaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LEDGER.SURCHARGEBYROUTE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLedgerRater::rateDiscount(const EmeaBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LEDGER.DISCOUNT", 1.25);
    if (in.quantity > 1000000) {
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
