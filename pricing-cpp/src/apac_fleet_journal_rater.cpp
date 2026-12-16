// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_journal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetJournalRater::ApacFleetJournalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet journal");
    }
}

double ApacFleetJournalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetJournalRater::baseRate(const ApacFleetJournalInput& in) const {
    const double rate = lookup("APAC_FLEET_JOURNAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacFleetJournalRater::validate(const ApacFleetJournalInput& in) const {
    std::vector<std::string> problems;
    if (in.journal_no.empty()) problems.emplace_back("journal no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacFleetJournalRater::rateCommissionByRoute(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.COMMISSIONBYROUTE", 0.85);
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

double ApacFleetJournalRater::rateLevyByAge(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.LEVYBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetJournalRater::rateLoadingForPeril(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.LOADINGFORPERIL", 1.00);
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

double ApacFleetJournalRater::rateCommissionByClass(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.COMMISSIONBYCLASS", 0.85);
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

double ApacFleetJournalRater::rateReserveByClass(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.RESERVEBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetJournalRater::rateBrokerageByAge(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.BROKERAGEBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetJournalRater::rateDiscountByAge(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.DISCOUNTBYAGE", 1.00);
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

double ApacFleetJournalRater::rateLoadingByRoute(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.LOADINGBYROUTE", 1.10);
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

double ApacFleetJournalRater::rateBrokerageByClass(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.BROKERAGEBYCLASS", 0.95);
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

double ApacFleetJournalRater::rateCommissionForPeril(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.COMMISSIONFORPERIL", 1.25);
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

double ApacFleetJournalRater::rateDiscountByRoute(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.DISCOUNTBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetJournalRater::rateSurchargeByRoute(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.SURCHARGEBYROUTE", 1.25);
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

double ApacFleetJournalRater::rateExcessByClass(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.EXCESSBYCLASS", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetJournalRater::rateSurchargeForTerm(const ApacFleetJournalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_JOURNAL.SURCHARGEFORTERM", 1.00);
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

}  // namespace qnm::pricing
