// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceJournalRater::GulfReinsuranceJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance journal");
    }
}

double GulfReinsuranceJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceJournalRater::baseRate(const GulfReinsuranceJournalInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_JOURNAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfReinsuranceJournalRater::validate(const GulfReinsuranceJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfReinsuranceJournalRater::rateCommissionByClass(const GulfReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_JOURNAL.COMMISSIONBYCLASS", 0.95);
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

double GulfReinsuranceJournalRater::rateCommissionForTerm(const GulfReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_JOURNAL.COMMISSIONFORTERM", 0.95);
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

double GulfReinsuranceJournalRater::rateLoadingByRoute(const GulfReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_JOURNAL.LOADINGBYROUTE", 1.25);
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

double GulfReinsuranceJournalRater::rateBrokerageByRoute(const GulfReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_JOURNAL.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceJournalRater::rateLevy(const GulfReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_JOURNAL.LEVY", 1.25);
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

double GulfReinsuranceJournalRater::rateReserveByRoute(const GulfReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_JOURNAL.RESERVEBYROUTE", 0.95);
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

double GulfReinsuranceJournalRater::rateExcessByRoute(const GulfReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_JOURNAL.EXCESSBYROUTE", 0.95);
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

double GulfReinsuranceJournalRater::rateExcessByClass(const GulfReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_JOURNAL.EXCESSBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceJournalRater::rateLevyByClass(const GulfReinsuranceJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_JOURNAL.LEVYBYCLASS", 0.95);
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

}  // namespace qnm::pricing
