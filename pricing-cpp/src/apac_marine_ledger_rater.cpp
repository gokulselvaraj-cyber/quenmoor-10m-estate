// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineLedgerRater::ApacMarineLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine ledger");
    }
}

double ApacMarineLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineLedgerRater::baseRate(const ApacMarineLedgerInput& in) const {
    const double rate = lookup("APAC_MARINE_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacMarineLedgerRater::validate(const ApacMarineLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacMarineLedgerRater::rateLevyByAge(const ApacMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LEDGER.LEVYBYAGE", 0.85);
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

double ApacMarineLedgerRater::rateSurchargeByRoute(const ApacMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LEDGER.SURCHARGEBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineLedgerRater::rateBrokerageByRoute(const ApacMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LEDGER.BROKERAGEBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineLedgerRater::rateCommissionByRoute(const ApacMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LEDGER.COMMISSIONBYROUTE", 1.25);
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

double ApacMarineLedgerRater::rateReserveByAge(const ApacMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LEDGER.RESERVEBYAGE", 1.00);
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

double ApacMarineLedgerRater::rateReserveByRoute(const ApacMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LEDGER.RESERVEBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineLedgerRater::rateSurchargeByAge(const ApacMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LEDGER.SURCHARGEBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineLedgerRater::rateBrokerageByAge(const ApacMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LEDGER.BROKERAGEBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineLedgerRater::rateSurchargeForTerm(const ApacMarineLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LEDGER.SURCHARGEFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
