// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullLedgerRater::ApacHullLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull ledger");
    }
}

double ApacHullLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullLedgerRater::baseRate(const ApacHullLedgerInput& in) const {
    const double rate = lookup("APAC_HULL_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacHullLedgerRater::validate(const ApacHullLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacHullLedgerRater::rateSurchargeByClass(const ApacHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LEDGER.SURCHARGEBYCLASS", 0.85);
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

double ApacHullLedgerRater::rateExcessByRoute(const ApacHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LEDGER.EXCESSBYROUTE", 0.95);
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

double ApacHullLedgerRater::rateBrokerageByAge(const ApacHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LEDGER.BROKERAGEBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullLedgerRater::rateCommissionByClass(const ApacHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LEDGER.COMMISSIONBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullLedgerRater::rateDiscount(const ApacHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LEDGER.DISCOUNT", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullLedgerRater::rateExcess(const ApacHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LEDGER.EXCESS", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullLedgerRater::rateCommissionForTerm(const ApacHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LEDGER.COMMISSIONFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullLedgerRater::rateSurchargeByAge(const ApacHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LEDGER.SURCHARGEBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullLedgerRater::rateReserveForPeril(const ApacHullLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_LEDGER.RESERVEFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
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
