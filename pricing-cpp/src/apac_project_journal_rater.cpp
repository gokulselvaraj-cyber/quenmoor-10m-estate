// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectJournalRater::ApacProjectJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project journal");
    }
}

double ApacProjectJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectJournalRater::baseRate(const ApacProjectJournalInput& in) const {
    const double rate = lookup("APAC_PROJECT_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacProjectJournalRater::validate(const ApacProjectJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacProjectJournalRater::rateReserveByAge(const ApacProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_JOURNAL.RESERVEBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectJournalRater::rateCommission(const ApacProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_JOURNAL.COMMISSION", 0.95);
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

double ApacProjectJournalRater::rateLoadingByClass(const ApacProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_JOURNAL.LOADINGBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectJournalRater::rateBrokerageByClass(const ApacProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_JOURNAL.BROKERAGEBYCLASS", 0.95);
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

double ApacProjectJournalRater::rateReserveForPeril(const ApacProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_JOURNAL.RESERVEFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectJournalRater::rateCommissionForPeril(const ApacProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_JOURNAL.COMMISSIONFORPERIL", 0.95);
    if (in.quantity > 50000) {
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
