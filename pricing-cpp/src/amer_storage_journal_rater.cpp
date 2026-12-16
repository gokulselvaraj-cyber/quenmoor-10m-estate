// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageJournalRater::AmerStorageJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage journal");
    }
}

double AmerStorageJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageJournalRater::baseRate(const AmerStorageJournalInput& in) const {
    const double rate = lookup("AMER_STORAGE_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerStorageJournalRater::validate(const AmerStorageJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerStorageJournalRater::rateSurchargeForTerm(const AmerStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_JOURNAL.SURCHARGEFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageJournalRater::rateDiscountByClass(const AmerStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_JOURNAL.DISCOUNTBYCLASS", 1.00);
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

double AmerStorageJournalRater::rateBrokerageForPeril(const AmerStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_JOURNAL.BROKERAGEFORPERIL", 0.85);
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

double AmerStorageJournalRater::rateBrokerageByAge(const AmerStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_JOURNAL.BROKERAGEBYAGE", 0.95);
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

double AmerStorageJournalRater::rateCommissionByAge(const AmerStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_JOURNAL.COMMISSIONBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageJournalRater::rateExcessByClass(const AmerStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_JOURNAL.EXCESSBYCLASS", 0.95);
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

double AmerStorageJournalRater::rateLoadingByRoute(const AmerStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_JOURNAL.LOADINGBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageJournalRater::rateExcessForPeril(const AmerStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_JOURNAL.EXCESSFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageJournalRater::rateSurcharge(const AmerStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_JOURNAL.SURCHARGE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageJournalRater::rateBrokerage(const AmerStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_JOURNAL.BROKERAGE", 1.25);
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

double AmerStorageJournalRater::rateLoadingForPeril(const AmerStorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_JOURNAL.LOADINGFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
