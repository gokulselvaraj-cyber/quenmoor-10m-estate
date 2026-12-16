// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullLedgerRater::HullLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull ledger");
    }
}

double HullLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullLedgerRater::baseRate(const HullLedgerInput& in) const {
    const double rate = lookup("HULL_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> HullLedgerRater::validate(const HullLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double HullLedgerRater::rateReserveByAge(const HullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LEDGER.RESERVEBYAGE", 0.85);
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

double HullLedgerRater::rateLevyByAge(const HullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LEDGER.LEVYBYAGE", 0.85);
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

double HullLedgerRater::rateLevyByRoute(const HullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LEDGER.LEVYBYROUTE", 1.00);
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

double HullLedgerRater::rateCommissionForPeril(const HullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LEDGER.COMMISSIONFORPERIL", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullLedgerRater::rateLevyForPeril(const HullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LEDGER.LEVYFORPERIL", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullLedgerRater::rateSurchargeByAge(const HullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LEDGER.SURCHARGEBYAGE", 0.85);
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

double HullLedgerRater::rateCommission(const HullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LEDGER.COMMISSION", 1.25);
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

double HullLedgerRater::rateBrokerageForPeril(const HullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LEDGER.BROKERAGEFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullLedgerRater::rateDiscountByRoute(const HullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LEDGER.DISCOUNTBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullLedgerRater::rateCommissionByClass(const HullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LEDGER.COMMISSIONBYCLASS", 1.10);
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

double HullLedgerRater::rateReserveByClass(const HullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LEDGER.RESERVEBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
