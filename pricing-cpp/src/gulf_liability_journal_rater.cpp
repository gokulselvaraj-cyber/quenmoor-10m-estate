// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityJournalRater::GulfLiabilityJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability journal");
    }
}

double GulfLiabilityJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityJournalRater::baseRate(const GulfLiabilityJournalInput& in) const {
    const double rate = lookup("GULF_LIABILITY_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfLiabilityJournalRater::validate(const GulfLiabilityJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfLiabilityJournalRater::rateSurchargeByRoute(const GulfLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_JOURNAL.SURCHARGEBYROUTE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityJournalRater::rateExcessForTerm(const GulfLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_JOURNAL.EXCESSFORTERM", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityJournalRater::rateLoadingByRoute(const GulfLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_JOURNAL.LOADINGBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityJournalRater::rateExcessByAge(const GulfLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_JOURNAL.EXCESSBYAGE", 0.95);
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

double GulfLiabilityJournalRater::rateLevyByAge(const GulfLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_JOURNAL.LEVYBYAGE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityJournalRater::rateSurchargeByClass(const GulfLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_JOURNAL.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityJournalRater::rateCommissionForTerm(const GulfLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_JOURNAL.COMMISSIONFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityJournalRater::rateLoadingByClass(const GulfLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_JOURNAL.LOADINGBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityJournalRater::rateLevyByClass(const GulfLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_JOURNAL.LEVYBYCLASS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityJournalRater::rateLevyByRoute(const GulfLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_JOURNAL.LEVYBYROUTE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityJournalRater::rateReserveByAge(const GulfLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_JOURNAL.RESERVEBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
