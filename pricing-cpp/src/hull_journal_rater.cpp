// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullJournalRater::HullJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull journal");
    }
}

double HullJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullJournalRater::baseRate(const HullJournalInput& in) const {
    const double rate = lookup("HULL_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> HullJournalRater::validate(const HullJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double HullJournalRater::rateReserve(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.RESERVE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullJournalRater::rateLevyForTerm(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.LEVYFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullJournalRater::rateCommissionByRoute(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.COMMISSIONBYROUTE", 0.85);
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

double HullJournalRater::rateDiscountForPeril(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.DISCOUNTFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullJournalRater::rateDiscountByClass(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.DISCOUNTBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullJournalRater::rateExcessByRoute(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.EXCESSBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullJournalRater::rateDiscount(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.DISCOUNT", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullJournalRater::rateLevyByAge(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.LEVYBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullJournalRater::rateReserveByAge(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.RESERVEBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullJournalRater::rateDiscountByAge(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.DISCOUNTBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullJournalRater::rateBrokerageForTerm(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.BROKERAGEFORTERM", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullJournalRater::rateBrokerageByRoute(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.BROKERAGEBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullJournalRater::rateSurchargeByAge(const HullJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_JOURNAL.SURCHARGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
