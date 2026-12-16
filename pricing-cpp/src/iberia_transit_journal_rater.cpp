// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitJournalRater::IberiaTransitJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit journal");
    }
}

double IberiaTransitJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitJournalRater::baseRate(const IberiaTransitJournalInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaTransitJournalRater::validate(const IberiaTransitJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double IberiaTransitJournalRater::rateCommissionByRoute(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.COMMISSIONBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitJournalRater::rateLevyForTerm(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.LEVYFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitJournalRater::rateSurchargeByAge(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.SURCHARGEBYAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitJournalRater::rateSurchargeByClass(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.SURCHARGEBYCLASS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitJournalRater::rateLoading(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.LOADING", 1.25);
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

double IberiaTransitJournalRater::rateExcessForTerm(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.EXCESSFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitJournalRater::rateDiscountByRoute(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.DISCOUNTBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitJournalRater::rateCommission(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.COMMISSION", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitJournalRater::rateSurchargeForPeril(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitJournalRater::rateCommissionByClass(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.COMMISSIONBYCLASS", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitJournalRater::rateReserveForPeril(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.RESERVEFORPERIL", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitJournalRater::rateExcess(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.EXCESS", 1.10);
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

double IberiaTransitJournalRater::rateExcessByAge(const IberiaTransitJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_JOURNAL.EXCESSBYAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
