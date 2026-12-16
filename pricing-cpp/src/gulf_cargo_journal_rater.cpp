// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoJournalRater::GulfCargoJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo journal");
    }
}

double GulfCargoJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoJournalRater::baseRate(const GulfCargoJournalInput& in) const {
    const double rate = lookup("GULF_CARGO_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfCargoJournalRater::validate(const GulfCargoJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfCargoJournalRater::rateSurchargeByRoute(const GulfCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_JOURNAL.SURCHARGEBYROUTE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoJournalRater::rateExcessForTerm(const GulfCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_JOURNAL.EXCESSFORTERM", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoJournalRater::rateSurchargeForTerm(const GulfCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_JOURNAL.SURCHARGEFORTERM", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoJournalRater::rateLoadingForPeril(const GulfCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_JOURNAL.LOADINGFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoJournalRater::rateReserveByRoute(const GulfCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_JOURNAL.RESERVEBYROUTE", 0.85);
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

double GulfCargoJournalRater::rateLoadingByAge(const GulfCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_JOURNAL.LOADINGBYAGE", 0.95);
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

double GulfCargoJournalRater::rateReserveForTerm(const GulfCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_JOURNAL.RESERVEFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoJournalRater::rateBrokerageByClass(const GulfCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_JOURNAL.BROKERAGEBYCLASS", 0.95);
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

double GulfCargoJournalRater::rateExcessForPeril(const GulfCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_JOURNAL.EXCESSFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoJournalRater::rateLevyForPeril(const GulfCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_JOURNAL.LEVYFORPERIL", 1.25);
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

double GulfCargoJournalRater::rateBrokerage(const GulfCargoJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_JOURNAL.BROKERAGE", 0.95);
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

}  // namespace qnm::pricing
