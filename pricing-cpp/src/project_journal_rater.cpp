// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectJournalRater::ProjectJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project journal");
    }
}

double ProjectJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectJournalRater::baseRate(const ProjectJournalInput& in) const {
    const double rate = lookup("PROJECT_JOURNAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ProjectJournalRater::validate(const ProjectJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ProjectJournalRater::rateLevyByAge(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.LEVYBYAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectJournalRater::rateLoadingForPeril(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.LOADINGFORPERIL", 1.25);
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

double ProjectJournalRater::rateLevyForPeril(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.LEVYFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectJournalRater::rateLevyByClass(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.LEVYBYCLASS", 0.95);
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

double ProjectJournalRater::rateReserveByRoute(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.RESERVEBYROUTE", 0.95);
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

double ProjectJournalRater::rateSurchargeByClass(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.SURCHARGEBYCLASS", 1.10);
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

double ProjectJournalRater::rateLoadingByClass(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.LOADINGBYCLASS", 1.25);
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

double ProjectJournalRater::rateReserveForTerm(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.RESERVEFORTERM", 1.25);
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

double ProjectJournalRater::rateLoadingForTerm(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.LOADINGFORTERM", 0.85);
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

double ProjectJournalRater::rateSurchargeByAge(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.SURCHARGEBYAGE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectJournalRater::rateSurcharge(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.SURCHARGE", 1.10);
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

double ProjectJournalRater::rateBrokerageForTerm(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.BROKERAGEFORTERM", 1.25);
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

double ProjectJournalRater::rateReserveByClass(const ProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_JOURNAL.RESERVEBYCLASS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
