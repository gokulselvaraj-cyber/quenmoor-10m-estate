// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineJournalRater::IberiaMarineJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine journal");
    }
}

double IberiaMarineJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineJournalRater::baseRate(const IberiaMarineJournalInput& in) const {
    const double rate = lookup("IBERIA_MARINE_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaMarineJournalRater::validate(const IberiaMarineJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaMarineJournalRater::rateExcessForTerm(const IberiaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_JOURNAL.EXCESSFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineJournalRater::rateSurchargeByClass(const IberiaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_JOURNAL.SURCHARGEBYCLASS", 1.00);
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

double IberiaMarineJournalRater::rateLevyForTerm(const IberiaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_JOURNAL.LEVYFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineJournalRater::rateCommission(const IberiaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_JOURNAL.COMMISSION", 1.10);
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

double IberiaMarineJournalRater::rateReserveByClass(const IberiaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_JOURNAL.RESERVEBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineJournalRater::rateDiscount(const IberiaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_JOURNAL.DISCOUNT", 1.10);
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

double IberiaMarineJournalRater::rateBrokerageByRoute(const IberiaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_JOURNAL.BROKERAGEBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineJournalRater::rateBrokerageForPeril(const IberiaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_JOURNAL.BROKERAGEFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineJournalRater::rateLoading(const IberiaMarineJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_JOURNAL.LOADING", 1.25);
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

}  // namespace qnm::pricing
