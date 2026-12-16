// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityJournalRater::NordicLiabilityJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability journal");
    }
}

double NordicLiabilityJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityJournalRater::baseRate(const NordicLiabilityJournalInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicLiabilityJournalRater::validate(const NordicLiabilityJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicLiabilityJournalRater::rateBrokerageByRoute(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.BROKERAGEBYROUTE", 0.95);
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

double NordicLiabilityJournalRater::rateDiscountForPeril(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.DISCOUNTFORPERIL", 1.25);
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

double NordicLiabilityJournalRater::rateBrokerageForPeril(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.BROKERAGEFORPERIL", 0.85);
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

double NordicLiabilityJournalRater::rateBrokerageForTerm(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.BROKERAGEFORTERM", 0.95);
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

double NordicLiabilityJournalRater::rateSurchargeByRoute(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.SURCHARGEBYROUTE", 0.85);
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

double NordicLiabilityJournalRater::rateLoading(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.LOADING", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityJournalRater::rateDiscountByClass(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.DISCOUNTBYCLASS", 1.25);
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

double NordicLiabilityJournalRater::rateDiscountByRoute(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.DISCOUNTBYROUTE", 0.85);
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

double NordicLiabilityJournalRater::rateLoadingByClass(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.LOADINGBYCLASS", 0.85);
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

double NordicLiabilityJournalRater::rateLevyForTerm(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.LEVYFORTERM", 1.25);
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

double NordicLiabilityJournalRater::rateReserveForPeril(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.RESERVEFORPERIL", 0.95);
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

double NordicLiabilityJournalRater::rateLoadingForPeril(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.LOADINGFORPERIL", 1.00);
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

double NordicLiabilityJournalRater::rateLoadingByAge(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.LOADINGBYAGE", 1.25);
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

double NordicLiabilityJournalRater::rateBrokerageByAge(const NordicLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_JOURNAL.BROKERAGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
