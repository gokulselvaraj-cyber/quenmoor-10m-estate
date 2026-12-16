// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectJournalRater::IberiaProjectJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project journal");
    }
}

double IberiaProjectJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectJournalRater::baseRate(const IberiaProjectJournalInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaProjectJournalRater::validate(const IberiaProjectJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaProjectJournalRater::rateReserveByClass(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.RESERVEBYCLASS", 0.95);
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

double IberiaProjectJournalRater::rateSurchargeByAge(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.SURCHARGEBYAGE", 1.10);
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

double IberiaProjectJournalRater::rateCommissionByRoute(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.COMMISSIONBYROUTE", 0.85);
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

double IberiaProjectJournalRater::rateBrokerageForTerm(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.BROKERAGEFORTERM", 1.00);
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

double IberiaProjectJournalRater::rateLoadingForTerm(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.LOADINGFORTERM", 1.10);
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

double IberiaProjectJournalRater::rateReserveByRoute(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.RESERVEBYROUTE", 1.00);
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

double IberiaProjectJournalRater::rateExcessByRoute(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.EXCESSBYROUTE", 1.10);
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

double IberiaProjectJournalRater::rateSurchargeForTerm(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.SURCHARGEFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectJournalRater::rateExcessForPeril(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.EXCESSFORPERIL", 1.10);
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

double IberiaProjectJournalRater::rateExcessByAge(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.EXCESSBYAGE", 1.00);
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

double IberiaProjectJournalRater::rateDiscountByClass(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.DISCOUNTBYCLASS", 1.00);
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

double IberiaProjectJournalRater::rateSurcharge(const IberiaProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_JOURNAL.SURCHARGE", 1.00);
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

}  // namespace qnm::pricing
