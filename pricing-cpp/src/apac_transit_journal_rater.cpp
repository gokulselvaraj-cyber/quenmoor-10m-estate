// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitJournalRater::ApacTransitJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit journal");
    }
}

double ApacTransitJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitJournalRater::baseRate(const ApacTransitJournalInput& in) const {
    const double rate = lookup("APAC_TRANSIT_JOURNAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacTransitJournalRater::validate(const ApacTransitJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacTransitJournalRater::rateLoadingForPeril(const ApacTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_JOURNAL.LOADINGFORPERIL", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitJournalRater::rateLoadingForTerm(const ApacTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_JOURNAL.LOADINGFORTERM", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitJournalRater::rateCommission(const ApacTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_JOURNAL.COMMISSION", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitJournalRater::rateBrokerageByClass(const ApacTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_JOURNAL.BROKERAGEBYCLASS", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitJournalRater::rateSurchargeByRoute(const ApacTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_JOURNAL.SURCHARGEBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitJournalRater::rateDiscountForPeril(const ApacTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_JOURNAL.DISCOUNTFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitJournalRater::rateDiscountByAge(const ApacTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_JOURNAL.DISCOUNTBYAGE", 0.85);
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

double ApacTransitJournalRater::rateBrokerageForTerm(const ApacTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_JOURNAL.BROKERAGEFORTERM", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitJournalRater::rateExcessByAge(const ApacTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_JOURNAL.EXCESSBYAGE", 0.85);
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

double ApacTransitJournalRater::rateLoadingByClass(const ApacTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_JOURNAL.LOADINGBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitJournalRater::rateBrokerage(const ApacTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_JOURNAL.BROKERAGE", 1.10);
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

}  // namespace qnm::pricing
