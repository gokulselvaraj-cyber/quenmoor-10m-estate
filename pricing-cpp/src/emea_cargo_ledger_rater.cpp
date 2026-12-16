// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoLedgerRater::EmeaCargoLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo ledger");
    }
}

double EmeaCargoLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoLedgerRater::baseRate(const EmeaCargoLedgerInput& in) const {
    const double rate = lookup("EMEA_CARGO_LEDGER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaCargoLedgerRater::validate(const EmeaCargoLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaCargoLedgerRater::rateLoadingByClass(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.LOADINGBYCLASS", 0.85);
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

double EmeaCargoLedgerRater::rateReserveForPeril(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.RESERVEFORPERIL", 0.85);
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

double EmeaCargoLedgerRater::rateBrokerageByRoute(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.BROKERAGEBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoLedgerRater::rateDiscount(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.DISCOUNT", 0.85);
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

double EmeaCargoLedgerRater::rateExcessByClass(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.EXCESSBYCLASS", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoLedgerRater::rateCommissionByAge(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.COMMISSIONBYAGE", 1.00);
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

double EmeaCargoLedgerRater::rateSurchargeForPeril(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.SURCHARGEFORPERIL", 0.95);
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

double EmeaCargoLedgerRater::rateLevy(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.LEVY", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoLedgerRater::rateSurchargeByAge(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.SURCHARGEBYAGE", 0.95);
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

double EmeaCargoLedgerRater::rateDiscountForTerm(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.DISCOUNTFORTERM", 0.85);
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

double EmeaCargoLedgerRater::rateReserveByClass(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.RESERVEBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoLedgerRater::rateLevyByRoute(const EmeaCargoLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_LEDGER.LEVYBYROUTE", 0.95);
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
