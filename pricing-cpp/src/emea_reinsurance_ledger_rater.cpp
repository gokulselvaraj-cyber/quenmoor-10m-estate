// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceLedgerRater::EmeaReinsuranceLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance ledger");
    }
}

double EmeaReinsuranceLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceLedgerRater::baseRate(const EmeaReinsuranceLedgerInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_LEDGER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceLedgerRater::validate(const EmeaReinsuranceLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaReinsuranceLedgerRater::rateCommissionByClass(const EmeaReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LEDGER.COMMISSIONBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLedgerRater::rateBrokerageByAge(const EmeaReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LEDGER.BROKERAGEBYAGE", 0.85);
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

double EmeaReinsuranceLedgerRater::rateDiscountByAge(const EmeaReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LEDGER.DISCOUNTBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLedgerRater::rateExcess(const EmeaReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LEDGER.EXCESS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLedgerRater::rateSurchargeByClass(const EmeaReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LEDGER.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLedgerRater::rateDiscount(const EmeaReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LEDGER.DISCOUNT", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLedgerRater::rateSurchargeByRoute(const EmeaReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LEDGER.SURCHARGEBYROUTE", 1.10);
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

double EmeaReinsuranceLedgerRater::rateLoadingByClass(const EmeaReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LEDGER.LOADINGBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLedgerRater::rateReserveForPeril(const EmeaReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LEDGER.RESERVEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
