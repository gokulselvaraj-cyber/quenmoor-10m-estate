// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandLedgerRater::InlandLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland ledger");
    }
}

double InlandLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandLedgerRater::baseRate(const InlandLedgerInput& in) const {
    const double rate = lookup("INLAND_LEDGER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> InlandLedgerRater::validate(const InlandLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double InlandLedgerRater::rateSurchargeByClass(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLedgerRater::rateLevyByAge(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.LEVYBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLedgerRater::rateExcess(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.EXCESS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLedgerRater::rateBrokerageForTerm(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.BROKERAGEFORTERM", 1.00);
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

double InlandLedgerRater::rateLoadingByClass(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.LOADINGBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLedgerRater::rateSurchargeByAge(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.SURCHARGEBYAGE", 0.85);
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

double InlandLedgerRater::rateLevyForTerm(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.LEVYFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLedgerRater::rateCommissionByClass(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.COMMISSIONBYCLASS", 1.10);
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

double InlandLedgerRater::rateLevyByClass(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.LEVYBYCLASS", 1.25);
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

double InlandLedgerRater::rateExcessByRoute(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLedgerRater::rateSurchargeForTerm(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.SURCHARGEFORTERM", 1.25);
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

double InlandLedgerRater::rateSurcharge(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.SURCHARGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLedgerRater::rateExcessByClass(const InlandLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LEDGER.EXCESSBYCLASS", 1.25);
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

}  // namespace qnm::pricing
