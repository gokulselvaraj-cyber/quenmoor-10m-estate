// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoJournalRater::ApacCargoJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo journal");
    }
}

double ApacCargoJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoJournalRater::baseRate(const ApacCargoJournalInput& in) const {
    const double rate = lookup("APAC_CARGO_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacCargoJournalRater::validate(const ApacCargoJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacCargoJournalRater::rateCommissionByRoute(const ApacCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_JOURNAL.COMMISSIONBYROUTE", 1.00);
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

double ApacCargoJournalRater::rateLevyByAge(const ApacCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_JOURNAL.LEVYBYAGE", 1.00);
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

double ApacCargoJournalRater::rateExcessByRoute(const ApacCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_JOURNAL.EXCESSBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoJournalRater::rateLevyByRoute(const ApacCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_JOURNAL.LEVYBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoJournalRater::rateLoadingForTerm(const ApacCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_JOURNAL.LOADINGFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoJournalRater::rateSurchargeForPeril(const ApacCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_JOURNAL.SURCHARGEFORPERIL", 1.00);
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

double ApacCargoJournalRater::rateCommissionByClass(const ApacCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_JOURNAL.COMMISSIONBYCLASS", 0.95);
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

double ApacCargoJournalRater::rateBrokerageByClass(const ApacCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_JOURNAL.BROKERAGEBYCLASS", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
