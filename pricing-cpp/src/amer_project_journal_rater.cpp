// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectJournalRater::AmerProjectJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project journal");
    }
}

double AmerProjectJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectJournalRater::baseRate(const AmerProjectJournalInput& in) const {
    const double rate = lookup("AMER_PROJECT_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerProjectJournalRater::validate(const AmerProjectJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerProjectJournalRater::rateCommissionByAge(const AmerProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_JOURNAL.COMMISSIONBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectJournalRater::rateDiscountForPeril(const AmerProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_JOURNAL.DISCOUNTFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectJournalRater::rateBrokerageByAge(const AmerProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_JOURNAL.BROKERAGEBYAGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectJournalRater::rateLevyForTerm(const AmerProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_JOURNAL.LEVYFORTERM", 0.85);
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

double AmerProjectJournalRater::rateSurchargeByRoute(const AmerProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_JOURNAL.SURCHARGEBYROUTE", 0.95);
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

double AmerProjectJournalRater::rateDiscountByClass(const AmerProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_JOURNAL.DISCOUNTBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectJournalRater::rateLevyByAge(const AmerProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_JOURNAL.LEVYBYAGE", 0.85);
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

double AmerProjectJournalRater::rateCommission(const AmerProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_JOURNAL.COMMISSION", 1.00);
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

double AmerProjectJournalRater::rateLevyForPeril(const AmerProjectJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_JOURNAL.LEVYFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
