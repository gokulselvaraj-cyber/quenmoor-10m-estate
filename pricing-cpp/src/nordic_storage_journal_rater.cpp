// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageJournalRater::NordicStorageJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage journal");
    }
}

double NordicStorageJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageJournalRater::baseRate(const NordicStorageJournalInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicStorageJournalRater::validate(const NordicStorageJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicStorageJournalRater::rateLevyByAge(const NordicStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_JOURNAL.LEVYBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageJournalRater::rateCommissionByRoute(const NordicStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_JOURNAL.COMMISSIONBYROUTE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageJournalRater::rateLevyForPeril(const NordicStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_JOURNAL.LEVYFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageJournalRater::rateCommissionByClass(const NordicStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_JOURNAL.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageJournalRater::rateSurchargeForPeril(const NordicStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_JOURNAL.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageJournalRater::rateLevyByRoute(const NordicStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_JOURNAL.LEVYBYROUTE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageJournalRater::rateLoadingForPeril(const NordicStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_JOURNAL.LOADINGFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageJournalRater::rateLevyByClass(const NordicStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_JOURNAL.LEVYBYCLASS", 0.95);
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

double NordicStorageJournalRater::rateSurchargeForTerm(const NordicStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_JOURNAL.SURCHARGEFORTERM", 0.95);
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

double NordicStorageJournalRater::rateBrokerageByRoute(const NordicStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_JOURNAL.BROKERAGEBYROUTE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
