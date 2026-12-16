// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreJournalRater::OffshoreJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore journal");
    }
}

double OffshoreJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreJournalRater::baseRate(const OffshoreJournalInput& in) const {
    const double rate = lookup("OFFSHORE_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> OffshoreJournalRater::validate(const OffshoreJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double OffshoreJournalRater::rateReserveForPeril(const OffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_JOURNAL.RESERVEFORPERIL", 0.85);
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

double OffshoreJournalRater::rateLoadingForTerm(const OffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_JOURNAL.LOADINGFORTERM", 1.00);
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

double OffshoreJournalRater::rateCommissionByAge(const OffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_JOURNAL.COMMISSIONBYAGE", 1.10);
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

double OffshoreJournalRater::rateSurchargeByClass(const OffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_JOURNAL.SURCHARGEBYCLASS", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreJournalRater::rateExcessByClass(const OffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_JOURNAL.EXCESSBYCLASS", 0.85);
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

double OffshoreJournalRater::rateDiscountForPeril(const OffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_JOURNAL.DISCOUNTFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreJournalRater::rateBrokerageByRoute(const OffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_JOURNAL.BROKERAGEBYROUTE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
