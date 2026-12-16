// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectLedgerRater::ApacProjectLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project ledger");
    }
}

double ApacProjectLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectLedgerRater::baseRate(const ApacProjectLedgerInput& in) const {
    const double rate = lookup("APAC_PROJECT_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacProjectLedgerRater::validate(const ApacProjectLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacProjectLedgerRater::rateReserveByClass(const ApacProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LEDGER.RESERVEBYCLASS", 0.85);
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

double ApacProjectLedgerRater::rateLoadingForTerm(const ApacProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LEDGER.LOADINGFORTERM", 1.10);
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

double ApacProjectLedgerRater::rateReserveForTerm(const ApacProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LEDGER.RESERVEFORTERM", 1.00);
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

double ApacProjectLedgerRater::rateLoadingByAge(const ApacProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LEDGER.LOADINGBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLedgerRater::rateDiscountForPeril(const ApacProjectLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LEDGER.DISCOUNTFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
