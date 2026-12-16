// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageJournalRater::StorageJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage journal");
    }
}

double StorageJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageJournalRater::baseRate(const StorageJournalInput& in) const {
    const double rate = lookup("STORAGE_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> StorageJournalRater::validate(const StorageJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double StorageJournalRater::rateLoadingByAge(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.LOADINGBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageJournalRater::rateBrokerageForPeril(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.BROKERAGEFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageJournalRater::rateDiscountForPeril(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.DISCOUNTFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageJournalRater::rateLoadingByClass(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.LOADINGBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageJournalRater::rateCommission(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.COMMISSION", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageJournalRater::rateLoadingForPeril(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.LOADINGFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageJournalRater::rateCommissionByClass(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.COMMISSIONBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageJournalRater::rateLoadingByRoute(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.LOADINGBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageJournalRater::rateSurchargeForPeril(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.SURCHARGEFORPERIL", 0.95);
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

double StorageJournalRater::rateReserveByRoute(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.RESERVEBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageJournalRater::rateExcessForTerm(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.EXCESSFORTERM", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageJournalRater::rateBrokerageByClass(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.BROKERAGEBYCLASS", 1.00);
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

double StorageJournalRater::rateDiscountByClass(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.DISCOUNTBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageJournalRater::rateBrokerage(const StorageJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_JOURNAL.BROKERAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
