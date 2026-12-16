// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerJournalRater::EmeaBrokerJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker journal");
    }
}

double EmeaBrokerJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerJournalRater::baseRate(const EmeaBrokerJournalInput& in) const {
    const double rate = lookup("EMEA_BROKER_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaBrokerJournalRater::validate(const EmeaBrokerJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaBrokerJournalRater::rateExcessByAge(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.EXCESSBYAGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerJournalRater::rateLevyByClass(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.LEVYBYCLASS", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerJournalRater::rateBrokerageForTerm(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.BROKERAGEFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerJournalRater::rateExcessForPeril(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerJournalRater::rateReserveForTerm(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.RESERVEFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerJournalRater::rateReserveByRoute(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.RESERVEBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerJournalRater::rateLoadingForPeril(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.LOADINGFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerJournalRater::rateSurchargeByAge(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.SURCHARGEBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerJournalRater::rateReserveByAge(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.RESERVEBYAGE", 0.95);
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

double EmeaBrokerJournalRater::rateBrokerageForPeril(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.BROKERAGEFORPERIL", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerJournalRater::rateCommissionByRoute(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.COMMISSIONBYROUTE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerJournalRater::rateReserveForPeril(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.RESERVEFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerJournalRater::rateExcess(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.EXCESS", 1.10);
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

double EmeaBrokerJournalRater::rateExcessByRoute(const EmeaBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_JOURNAL.EXCESSBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
