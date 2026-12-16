// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitLedgerRater::ApacTransitLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit ledger");
    }
}

double ApacTransitLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitLedgerRater::baseRate(const ApacTransitLedgerInput& in) const {
    const double rate = lookup("APAC_TRANSIT_LEDGER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacTransitLedgerRater::validate(const ApacTransitLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacTransitLedgerRater::rateBrokerageByAge(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.BROKERAGEBYAGE", 1.10);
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

double ApacTransitLedgerRater::rateCommissionByAge(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.COMMISSIONBYAGE", 0.95);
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

double ApacTransitLedgerRater::rateBrokerageByClass(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.BROKERAGEBYCLASS", 0.95);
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

double ApacTransitLedgerRater::rateDiscountForPeril(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.DISCOUNTFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLedgerRater::rateReserveByAge(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.RESERVEBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLedgerRater::rateSurchargeForTerm(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.SURCHARGEFORTERM", 0.95);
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

double ApacTransitLedgerRater::rateDiscountForTerm(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.DISCOUNTFORTERM", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLedgerRater::rateLevyForTerm(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.LEVYFORTERM", 0.95);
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

double ApacTransitLedgerRater::rateExcessForPeril(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLedgerRater::rateSurchargeForPeril(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.SURCHARGEFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLedgerRater::rateSurchargeByClass(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.SURCHARGEBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitLedgerRater::rateReserve(const ApacTransitLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_LEDGER.RESERVE", 1.00);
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

}  // namespace qnm::pricing
