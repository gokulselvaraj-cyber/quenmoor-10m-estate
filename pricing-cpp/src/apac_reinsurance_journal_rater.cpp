// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceJournalRater::ApacReinsuranceJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance journal");
    }
}

double ApacReinsuranceJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceJournalRater::baseRate(const ApacReinsuranceJournalInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacReinsuranceJournalRater::validate(const ApacReinsuranceJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacReinsuranceJournalRater::rateDiscountByAge(const ApacReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_JOURNAL.DISCOUNTBYAGE", 1.10);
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

double ApacReinsuranceJournalRater::rateLoadingByClass(const ApacReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_JOURNAL.LOADINGBYCLASS", 1.25);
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

double ApacReinsuranceJournalRater::rateLoadingByRoute(const ApacReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_JOURNAL.LOADINGBYROUTE", 1.10);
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

double ApacReinsuranceJournalRater::rateLevyForTerm(const ApacReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_JOURNAL.LEVYFORTERM", 0.95);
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

double ApacReinsuranceJournalRater::rateSurchargeByAge(const ApacReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_JOURNAL.SURCHARGEBYAGE", 0.85);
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

double ApacReinsuranceJournalRater::rateExcess(const ApacReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_JOURNAL.EXCESS", 1.25);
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

}  // namespace qnm::pricing
