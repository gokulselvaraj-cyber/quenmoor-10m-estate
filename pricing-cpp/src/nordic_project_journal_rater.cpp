// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectJournalRater::NordicProjectJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project journal");
    }
}

double NordicProjectJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectJournalRater::baseRate(const NordicProjectJournalInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_JOURNAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicProjectJournalRater::validate(const NordicProjectJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicProjectJournalRater::rateExcessByAge(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.EXCESSBYAGE", 0.85);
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

double NordicProjectJournalRater::rateExcessByRoute(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.EXCESSBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectJournalRater::rateLoadingForPeril(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.LOADINGFORPERIL", 0.95);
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

double NordicProjectJournalRater::rateBrokerageByAge(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.BROKERAGEBYAGE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectJournalRater::rateLoadingByRoute(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.LOADINGBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectJournalRater::rateReserveForPeril(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.RESERVEFORPERIL", 0.95);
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

double NordicProjectJournalRater::rateDiscountForTerm(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.DISCOUNTFORTERM", 1.10);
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

double NordicProjectJournalRater::rateReserveByRoute(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.RESERVEBYROUTE", 1.10);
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

double NordicProjectJournalRater::rateLoadingByClass(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.LOADINGBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectJournalRater::rateLoadingByAge(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.LOADINGBYAGE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectJournalRater::rateCommissionForTerm(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.COMMISSIONFORTERM", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectJournalRater::rateLoading(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.LOADING", 0.95);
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

double NordicProjectJournalRater::rateSurchargeByClass(const NordicProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_JOURNAL.SURCHARGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
