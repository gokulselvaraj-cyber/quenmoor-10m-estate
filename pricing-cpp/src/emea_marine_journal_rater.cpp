// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineJournalRater::EmeaMarineJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine journal");
    }
}

double EmeaMarineJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineJournalRater::baseRate(const EmeaMarineJournalInput& in) const {
    const double rate = lookup("EMEA_MARINE_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaMarineJournalRater::validate(const EmeaMarineJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaMarineJournalRater::rateLoadingForTerm(const EmeaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_JOURNAL.LOADINGFORTERM", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineJournalRater::rateSurchargeByClass(const EmeaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_JOURNAL.SURCHARGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineJournalRater::rateReserveForTerm(const EmeaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_JOURNAL.RESERVEFORTERM", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineJournalRater::rateSurchargeForPeril(const EmeaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_JOURNAL.SURCHARGEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineJournalRater::rateReserveForPeril(const EmeaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_JOURNAL.RESERVEFORPERIL", 1.25);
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

double EmeaMarineJournalRater::rateLoadingByAge(const EmeaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_JOURNAL.LOADINGBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineJournalRater::rateSurcharge(const EmeaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_JOURNAL.SURCHARGE", 0.95);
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

double EmeaMarineJournalRater::rateDiscountByAge(const EmeaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_JOURNAL.DISCOUNTBYAGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineJournalRater::rateLoadingByClass(const EmeaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_JOURNAL.LOADINGBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
