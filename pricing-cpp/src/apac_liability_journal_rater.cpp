// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityJournalRater::ApacLiabilityJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability journal");
    }
}

double ApacLiabilityJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityJournalRater::baseRate(const ApacLiabilityJournalInput& in) const {
    const double rate = lookup("APAC_LIABILITY_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacLiabilityJournalRater::validate(const ApacLiabilityJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacLiabilityJournalRater::rateBrokerageByAge(const ApacLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_JOURNAL.BROKERAGEBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityJournalRater::rateReserveByRoute(const ApacLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_JOURNAL.RESERVEBYROUTE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityJournalRater::rateExcessForTerm(const ApacLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_JOURNAL.EXCESSFORTERM", 1.25);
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

double ApacLiabilityJournalRater::rateLoadingByClass(const ApacLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_JOURNAL.LOADINGBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityJournalRater::rateCommissionByAge(const ApacLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_JOURNAL.COMMISSIONBYAGE", 1.10);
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

double ApacLiabilityJournalRater::rateSurchargeForPeril(const ApacLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_JOURNAL.SURCHARGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityJournalRater::rateLoadingByRoute(const ApacLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_JOURNAL.LOADINGBYROUTE", 0.95);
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

double ApacLiabilityJournalRater::rateDiscountByAge(const ApacLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_JOURNAL.DISCOUNTBYAGE", 1.10);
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

double ApacLiabilityJournalRater::rateLevyByClass(const ApacLiabilityJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_JOURNAL.LEVYBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
