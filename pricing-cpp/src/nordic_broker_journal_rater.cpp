// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerJournalRater::NordicBrokerJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker journal");
    }
}

double NordicBrokerJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerJournalRater::baseRate(const NordicBrokerJournalInput& in) const {
    const double rate = lookup("NORDIC_BROKER_JOURNAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicBrokerJournalRater::validate(const NordicBrokerJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicBrokerJournalRater::rateCommissionByRoute(const NordicBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_JOURNAL.COMMISSIONBYROUTE", 1.00);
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

double NordicBrokerJournalRater::rateCommission(const NordicBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_JOURNAL.COMMISSION", 0.85);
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

double NordicBrokerJournalRater::rateSurchargeByAge(const NordicBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_JOURNAL.SURCHARGEBYAGE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerJournalRater::rateExcess(const NordicBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_JOURNAL.EXCESS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerJournalRater::rateSurcharge(const NordicBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_JOURNAL.SURCHARGE", 1.10);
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

double NordicBrokerJournalRater::rateCommissionForPeril(const NordicBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_JOURNAL.COMMISSIONFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerJournalRater::rateReserveByAge(const NordicBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_JOURNAL.RESERVEBYAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerJournalRater::rateLevyForTerm(const NordicBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_JOURNAL.LEVYFORTERM", 1.25);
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

double NordicBrokerJournalRater::rateDiscountForPeril(const NordicBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_JOURNAL.DISCOUNTFORPERIL", 1.10);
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

double NordicBrokerJournalRater::rateLoadingForPeril(const NordicBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_JOURNAL.LOADINGFORPERIL", 1.10);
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

double NordicBrokerJournalRater::rateBrokerage(const NordicBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_JOURNAL.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
