// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandJournalRater::EmeaInlandJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland journal");
    }
}

double EmeaInlandJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandJournalRater::baseRate(const EmeaInlandJournalInput& in) const {
    const double rate = lookup("EMEA_INLAND_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaInlandJournalRater::validate(const EmeaInlandJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaInlandJournalRater::rateSurchargeByAge(const EmeaInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_JOURNAL.SURCHARGEBYAGE", 1.00);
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

double EmeaInlandJournalRater::rateCommissionByAge(const EmeaInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_JOURNAL.COMMISSIONBYAGE", 1.25);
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

double EmeaInlandJournalRater::rateLevy(const EmeaInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_JOURNAL.LEVY", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandJournalRater::rateReserveByRoute(const EmeaInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_JOURNAL.RESERVEBYROUTE", 1.00);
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

double EmeaInlandJournalRater::rateLevyByRoute(const EmeaInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_JOURNAL.LEVYBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandJournalRater::rateSurchargeForTerm(const EmeaInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_JOURNAL.SURCHARGEFORTERM", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandJournalRater::rateSurcharge(const EmeaInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_JOURNAL.SURCHARGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandJournalRater::rateLoadingForTerm(const EmeaInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_JOURNAL.LOADINGFORTERM", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandJournalRater::rateDiscount(const EmeaInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_JOURNAL.DISCOUNT", 1.25);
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

double EmeaInlandJournalRater::rateReserve(const EmeaInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_JOURNAL.RESERVE", 1.10);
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

double EmeaInlandJournalRater::rateBrokerageByAge(const EmeaInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_JOURNAL.BROKERAGEBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
