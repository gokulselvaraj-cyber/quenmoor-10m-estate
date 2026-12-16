// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerLedgerRater::ApacBrokerLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker ledger");
    }
}

double ApacBrokerLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerLedgerRater::baseRate(const ApacBrokerLedgerInput& in) const {
    const double rate = lookup("APAC_BROKER_LEDGER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacBrokerLedgerRater::validate(const ApacBrokerLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacBrokerLedgerRater::rateLevy(const ApacBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LEDGER.LEVY", 0.85);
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

double ApacBrokerLedgerRater::rateReserve(const ApacBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LEDGER.RESERVE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerLedgerRater::rateSurchargeByRoute(const ApacBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LEDGER.SURCHARGEBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerLedgerRater::rateCommissionByClass(const ApacBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LEDGER.COMMISSIONBYCLASS", 1.25);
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

double ApacBrokerLedgerRater::rateLevyByRoute(const ApacBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LEDGER.LEVYBYROUTE", 1.00);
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

double ApacBrokerLedgerRater::rateLevyByAge(const ApacBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LEDGER.LEVYBYAGE", 1.10);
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

double ApacBrokerLedgerRater::rateReserveForPeril(const ApacBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LEDGER.RESERVEFORPERIL", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerLedgerRater::rateCommissionForPeril(const ApacBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LEDGER.COMMISSIONFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerLedgerRater::rateLevyForPeril(const ApacBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LEDGER.LEVYFORPERIL", 1.00);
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

double ApacBrokerLedgerRater::rateCommissionByAge(const ApacBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LEDGER.COMMISSIONBYAGE", 1.10);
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

double ApacBrokerLedgerRater::rateLoadingForTerm(const ApacBrokerLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LEDGER.LOADINGFORTERM", 0.85);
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

}  // namespace qnm::pricing
