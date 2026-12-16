// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreJournalRater::ApacOffshoreJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore journal");
    }
}

double ApacOffshoreJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreJournalRater::baseRate(const ApacOffshoreJournalInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacOffshoreJournalRater::validate(const ApacOffshoreJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacOffshoreJournalRater::rateSurchargeForPeril(const ApacOffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_JOURNAL.SURCHARGEFORPERIL", 1.10);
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

double ApacOffshoreJournalRater::rateLoadingByClass(const ApacOffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_JOURNAL.LOADINGBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreJournalRater::rateLevyByClass(const ApacOffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_JOURNAL.LEVYBYCLASS", 1.00);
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

double ApacOffshoreJournalRater::rateLevyForTerm(const ApacOffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_JOURNAL.LEVYFORTERM", 1.10);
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

double ApacOffshoreJournalRater::rateDiscountByAge(const ApacOffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_JOURNAL.DISCOUNTBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreJournalRater::rateExcessByRoute(const ApacOffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_JOURNAL.EXCESSBYROUTE", 0.95);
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

double ApacOffshoreJournalRater::rateCommissionForPeril(const ApacOffshoreJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_JOURNAL.COMMISSIONFORPERIL", 0.95);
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
