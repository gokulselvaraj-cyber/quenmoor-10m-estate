// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoCessionRater::EmeaCargoCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo cession");
    }
}

double EmeaCargoCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoCessionRater::baseRate(const EmeaCargoCessionInput& in) const {
    const double rate = lookup("EMEA_CARGO_CESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaCargoCessionRater::validate(const EmeaCargoCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaCargoCessionRater::rateLoadingByRoute(const EmeaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CESSION.LOADINGBYROUTE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCessionRater::rateBrokerageByRoute(const EmeaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CESSION.BROKERAGEBYROUTE", 0.85);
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

double EmeaCargoCessionRater::rateLevyByClass(const EmeaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CESSION.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCessionRater::rateReserveForTerm(const EmeaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CESSION.RESERVEFORTERM", 0.85);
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

double EmeaCargoCessionRater::rateSurcharge(const EmeaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CESSION.SURCHARGE", 0.95);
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

double EmeaCargoCessionRater::rateBrokerageByClass(const EmeaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CESSION.BROKERAGEBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCessionRater::rateSurchargeByRoute(const EmeaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CESSION.SURCHARGEBYROUTE", 0.85);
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

double EmeaCargoCessionRater::rateBrokerageForPeril(const EmeaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CESSION.BROKERAGEFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCessionRater::rateExcessByRoute(const EmeaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CESSION.EXCESSBYROUTE", 1.00);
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

double EmeaCargoCessionRater::rateReserveByRoute(const EmeaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CESSION.RESERVEBYROUTE", 1.25);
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

double EmeaCargoCessionRater::rateCommission(const EmeaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CESSION.COMMISSION", 0.85);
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

}  // namespace qnm::pricing
