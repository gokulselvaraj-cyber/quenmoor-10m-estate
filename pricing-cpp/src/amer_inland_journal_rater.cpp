// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandJournalRater::AmerInlandJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland journal");
    }
}

double AmerInlandJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandJournalRater::baseRate(const AmerInlandJournalInput& in) const {
    const double rate = lookup("AMER_INLAND_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerInlandJournalRater::validate(const AmerInlandJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerInlandJournalRater::rateLoadingForTerm(const AmerInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_JOURNAL.LOADINGFORTERM", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandJournalRater::rateReserveByAge(const AmerInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_JOURNAL.RESERVEBYAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandJournalRater::rateSurchargeByClass(const AmerInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_JOURNAL.SURCHARGEBYCLASS", 1.10);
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

double AmerInlandJournalRater::rateLoadingByAge(const AmerInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_JOURNAL.LOADINGBYAGE", 1.00);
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

double AmerInlandJournalRater::rateSurchargeByAge(const AmerInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_JOURNAL.SURCHARGEBYAGE", 0.85);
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

double AmerInlandJournalRater::rateLevyForPeril(const AmerInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_JOURNAL.LEVYFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandJournalRater::rateReserve(const AmerInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_JOURNAL.RESERVE", 0.85);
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

double AmerInlandJournalRater::rateBrokerageByRoute(const AmerInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_JOURNAL.BROKERAGEBYROUTE", 0.95);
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

double AmerInlandJournalRater::rateDiscountForTerm(const AmerInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_JOURNAL.DISCOUNTFORTERM", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandJournalRater::rateCommissionForTerm(const AmerInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_JOURNAL.COMMISSIONFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandJournalRater::rateDiscountByAge(const AmerInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_JOURNAL.DISCOUNTBYAGE", 1.10);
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
