// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerJournalRater::AmerBrokerJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker journal");
    }
}

double AmerBrokerJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerJournalRater::baseRate(const AmerBrokerJournalInput& in) const {
    const double rate = lookup("AMER_BROKER_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerBrokerJournalRater::validate(const AmerBrokerJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerBrokerJournalRater::rateExcessByClass(const AmerBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_JOURNAL.EXCESSBYCLASS", 0.95);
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

double AmerBrokerJournalRater::rateSurchargeForTerm(const AmerBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_JOURNAL.SURCHARGEFORTERM", 1.10);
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

double AmerBrokerJournalRater::rateLevyForPeril(const AmerBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_JOURNAL.LEVYFORPERIL", 1.10);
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

double AmerBrokerJournalRater::rateExcessByRoute(const AmerBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_JOURNAL.EXCESSBYROUTE", 1.10);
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

double AmerBrokerJournalRater::rateReserveForPeril(const AmerBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_JOURNAL.RESERVEFORPERIL", 1.00);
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

double AmerBrokerJournalRater::rateSurchargeByAge(const AmerBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_JOURNAL.SURCHARGEBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerJournalRater::rateBrokerageByRoute(const AmerBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_JOURNAL.BROKERAGEBYROUTE", 0.85);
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

double AmerBrokerJournalRater::rateDiscountForTerm(const AmerBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_JOURNAL.DISCOUNTFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerJournalRater::rateCommissionForPeril(const AmerBrokerJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_JOURNAL.COMMISSIONFORPERIL", 0.85);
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

}  // namespace qnm::pricing
