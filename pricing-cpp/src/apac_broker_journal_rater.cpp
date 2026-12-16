// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerJournalRater::ApacBrokerJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker journal");
    }
}

double ApacBrokerJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerJournalRater::baseRate(const ApacBrokerJournalInput& in) const {
    const double rate = lookup("APAC_BROKER_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacBrokerJournalRater::validate(const ApacBrokerJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacBrokerJournalRater::rateReserveByRoute(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.RESERVEBYROUTE", 0.85);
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

double ApacBrokerJournalRater::rateLoading(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.LOADING", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerJournalRater::rateExcessByRoute(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.EXCESSBYROUTE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerJournalRater::rateBrokerageByAge(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.BROKERAGEBYAGE", 1.00);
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

double ApacBrokerJournalRater::rateLoadingByAge(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.LOADINGBYAGE", 1.10);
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

double ApacBrokerJournalRater::rateCommissionForTerm(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.COMMISSIONFORTERM", 0.85);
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

double ApacBrokerJournalRater::rateReserveForPeril(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.RESERVEFORPERIL", 1.10);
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

double ApacBrokerJournalRater::rateLoadingByRoute(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.LOADINGBYROUTE", 0.85);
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

double ApacBrokerJournalRater::rateExcess(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.EXCESS", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerJournalRater::rateDiscountByClass(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.DISCOUNTBYCLASS", 1.10);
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

double ApacBrokerJournalRater::rateLevyByAge(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.LEVYBYAGE", 1.00);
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

double ApacBrokerJournalRater::rateExcessForTerm(const ApacBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_JOURNAL.EXCESSFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
