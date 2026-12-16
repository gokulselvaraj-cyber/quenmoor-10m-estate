// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerJournalRater::IberiaBrokerJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker journal");
    }
}

double IberiaBrokerJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerJournalRater::baseRate(const IberiaBrokerJournalInput& in) const {
    const double rate = lookup("IBERIA_BROKER_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaBrokerJournalRater::validate(const IberiaBrokerJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaBrokerJournalRater::rateSurchargeByAge(const IberiaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_JOURNAL.SURCHARGEBYAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerJournalRater::rateBrokerageForTerm(const IberiaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_JOURNAL.BROKERAGEFORTERM", 1.10);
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

double IberiaBrokerJournalRater::rateLoadingByClass(const IberiaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_JOURNAL.LOADINGBYCLASS", 1.00);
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

double IberiaBrokerJournalRater::rateReserve(const IberiaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_JOURNAL.RESERVE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerJournalRater::rateDiscountByClass(const IberiaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_JOURNAL.DISCOUNTBYCLASS", 1.25);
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

double IberiaBrokerJournalRater::rateLoading(const IberiaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_JOURNAL.LOADING", 1.25);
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

double IberiaBrokerJournalRater::rateSurchargeByClass(const IberiaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_JOURNAL.SURCHARGEBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerJournalRater::rateLoadingForPeril(const IberiaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_JOURNAL.LOADINGFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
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
