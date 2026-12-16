// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityLedgerRater::ApacLiabilityLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability ledger");
    }
}

double ApacLiabilityLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityLedgerRater::baseRate(const ApacLiabilityLedgerInput& in) const {
    const double rate = lookup("APAC_LIABILITY_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacLiabilityLedgerRater::validate(const ApacLiabilityLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacLiabilityLedgerRater::rateExcessByRoute(const ApacLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LEDGER.EXCESSBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLedgerRater::rateLevyByRoute(const ApacLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LEDGER.LEVYBYROUTE", 0.95);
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

double ApacLiabilityLedgerRater::rateSurchargeForTerm(const ApacLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LEDGER.SURCHARGEFORTERM", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLedgerRater::rateBrokerageByAge(const ApacLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LEDGER.BROKERAGEBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLedgerRater::rateLevy(const ApacLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LEDGER.LEVY", 0.95);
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

double ApacLiabilityLedgerRater::rateSurcharge(const ApacLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LEDGER.SURCHARGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLedgerRater::rateLevyForTerm(const ApacLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LEDGER.LEVYFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityLedgerRater::rateLevyForPeril(const ApacLiabilityLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_LEDGER.LEVYFORPERIL", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
