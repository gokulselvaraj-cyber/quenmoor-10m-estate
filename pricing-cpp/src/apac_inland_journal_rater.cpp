// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandJournalRater::ApacInlandJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland journal");
    }
}

double ApacInlandJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandJournalRater::baseRate(const ApacInlandJournalInput& in) const {
    const double rate = lookup("APAC_INLAND_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacInlandJournalRater::validate(const ApacInlandJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacInlandJournalRater::rateSurchargeByRoute(const ApacInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_JOURNAL.SURCHARGEBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandJournalRater::rateDiscountForPeril(const ApacInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_JOURNAL.DISCOUNTFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandJournalRater::rateDiscountByClass(const ApacInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_JOURNAL.DISCOUNTBYCLASS", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandJournalRater::rateLevyByRoute(const ApacInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_JOURNAL.LEVYBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandJournalRater::rateSurchargeByClass(const ApacInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_JOURNAL.SURCHARGEBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandJournalRater::rateCommissionForPeril(const ApacInlandJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_JOURNAL.COMMISSIONFORPERIL", 1.00);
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

}  // namespace qnm::pricing
