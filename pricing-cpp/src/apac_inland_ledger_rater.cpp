// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandLedgerRater::ApacInlandLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland ledger");
    }
}

double ApacInlandLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandLedgerRater::baseRate(const ApacInlandLedgerInput& in) const {
    const double rate = lookup("APAC_INLAND_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacInlandLedgerRater::validate(const ApacInlandLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacInlandLedgerRater::rateBrokerageForPeril(const ApacInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_LEDGER.BROKERAGEFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandLedgerRater::rateDiscountByRoute(const ApacInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_LEDGER.DISCOUNTBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandLedgerRater::rateCommission(const ApacInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_LEDGER.COMMISSION", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandLedgerRater::rateLevyByClass(const ApacInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_LEDGER.LEVYBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandLedgerRater::rateCommissionForTerm(const ApacInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_LEDGER.COMMISSIONFORTERM", 0.85);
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

double ApacInlandLedgerRater::rateSurchargeForTerm(const ApacInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_LEDGER.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandLedgerRater::rateBrokerageByRoute(const ApacInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_LEDGER.BROKERAGEBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandLedgerRater::rateLoadingByRoute(const ApacInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_LEDGER.LOADINGBYROUTE", 0.85);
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

double ApacInlandLedgerRater::rateLevyForPeril(const ApacInlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_LEDGER.LEVYFORPERIL", 0.95);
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

}  // namespace qnm::pricing
