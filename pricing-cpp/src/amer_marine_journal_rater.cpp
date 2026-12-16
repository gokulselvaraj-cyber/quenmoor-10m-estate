// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineJournalRater::AmerMarineJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine journal");
    }
}

double AmerMarineJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineJournalRater::baseRate(const AmerMarineJournalInput& in) const {
    const double rate = lookup("AMER_MARINE_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerMarineJournalRater::validate(const AmerMarineJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerMarineJournalRater::rateCommissionByAge(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.COMMISSIONBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineJournalRater::rateLevy(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.LEVY", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineJournalRater::rateLoadingByClass(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.LOADINGBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineJournalRater::rateLoadingByAge(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.LOADINGBYAGE", 1.00);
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

double AmerMarineJournalRater::rateBrokerageByClass(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.BROKERAGEBYCLASS", 1.25);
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

double AmerMarineJournalRater::rateDiscountByClass(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.DISCOUNTBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineJournalRater::rateLoading(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.LOADING", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineJournalRater::rateExcessForPeril(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.EXCESSFORPERIL", 1.10);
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

double AmerMarineJournalRater::rateLevyForTerm(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.LEVYFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineJournalRater::rateSurchargeByClass(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.SURCHARGEBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineJournalRater::rateExcessByRoute(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.EXCESSBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineJournalRater::rateBrokerage(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.BROKERAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineJournalRater::rateLevyByClass(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.LEVYBYCLASS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineJournalRater::rateExcessByAge(const AmerMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_JOURNAL.EXCESSBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
