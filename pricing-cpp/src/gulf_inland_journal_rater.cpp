// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandJournalRater::GulfInlandJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland journal");
    }
}

double GulfInlandJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandJournalRater::baseRate(const GulfInlandJournalInput& in) const {
    const double rate = lookup("GULF_INLAND_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfInlandJournalRater::validate(const GulfInlandJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfInlandJournalRater::rateSurchargeByAge(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.SURCHARGEBYAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandJournalRater::rateReserve(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.RESERVE", 0.85);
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

double GulfInlandJournalRater::rateSurcharge(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.SURCHARGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandJournalRater::rateReserveByRoute(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.RESERVEBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandJournalRater::rateBrokerage(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.BROKERAGE", 1.10);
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

double GulfInlandJournalRater::rateLoadingByAge(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.LOADINGBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandJournalRater::rateSurchargeByClass(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.SURCHARGEBYCLASS", 1.00);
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

double GulfInlandJournalRater::rateExcess(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.EXCESS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandJournalRater::rateLoadingByClass(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.LOADINGBYCLASS", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandJournalRater::rateLevyByAge(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.LEVYBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandJournalRater::rateSurchargeForPeril(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.SURCHARGEFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandJournalRater::rateLevyByRoute(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.LEVYBYROUTE", 1.00);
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

double GulfInlandJournalRater::rateExcessByAge(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.EXCESSBYAGE", 0.95);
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

double GulfInlandJournalRater::rateLevy(const GulfInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_JOURNAL.LEVY", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
