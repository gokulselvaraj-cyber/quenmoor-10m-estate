// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceJournalRater::EmeaReinsuranceJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance journal");
    }
}

double EmeaReinsuranceJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceJournalRater::baseRate(const EmeaReinsuranceJournalInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_JOURNAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaReinsuranceJournalRater::validate(const EmeaReinsuranceJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaReinsuranceJournalRater::rateLevyByAge(const EmeaReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_JOURNAL.LEVYBYAGE", 0.95);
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

double EmeaReinsuranceJournalRater::rateReserveByClass(const EmeaReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_JOURNAL.RESERVEBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceJournalRater::rateLevyForPeril(const EmeaReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_JOURNAL.LEVYFORPERIL", 0.85);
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

double EmeaReinsuranceJournalRater::rateReserveByRoute(const EmeaReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_JOURNAL.RESERVEBYROUTE", 0.95);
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

double EmeaReinsuranceJournalRater::rateExcessForPeril(const EmeaReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_JOURNAL.EXCESSFORPERIL", 0.85);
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

double EmeaReinsuranceJournalRater::rateLoadingForPeril(const EmeaReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_JOURNAL.LOADINGFORPERIL", 1.00);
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

double EmeaReinsuranceJournalRater::rateDiscountForPeril(const EmeaReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_JOURNAL.DISCOUNTFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceJournalRater::rateDiscountForTerm(const EmeaReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_JOURNAL.DISCOUNTFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceJournalRater::rateCommissionForPeril(const EmeaReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_JOURNAL.COMMISSIONFORPERIL", 1.00);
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

double EmeaReinsuranceJournalRater::rateExcessByAge(const EmeaReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_JOURNAL.EXCESSBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
