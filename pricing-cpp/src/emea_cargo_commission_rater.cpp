// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoCommissionRater::EmeaCargoCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo commission");
    }
}

double EmeaCargoCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoCommissionRater::baseRate(const EmeaCargoCommissionInput& in) const {
    const double rate = lookup("EMEA_CARGO_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaCargoCommissionRater::validate(const EmeaCargoCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaCargoCommissionRater::rateLoadingByClass(const EmeaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COMMISSION.LOADINGBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCommissionRater::rateExcessByAge(const EmeaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COMMISSION.EXCESSBYAGE", 1.00);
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

double EmeaCargoCommissionRater::rateBrokerageByRoute(const EmeaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COMMISSION.BROKERAGEBYROUTE", 1.10);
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

double EmeaCargoCommissionRater::rateSurchargeForPeril(const EmeaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COMMISSION.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCommissionRater::rateDiscountForPeril(const EmeaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COMMISSION.DISCOUNTFORPERIL", 0.85);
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

double EmeaCargoCommissionRater::rateLevy(const EmeaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COMMISSION.LEVY", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCommissionRater::rateLevyForTerm(const EmeaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COMMISSION.LEVYFORTERM", 1.25);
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

double EmeaCargoCommissionRater::rateDiscountByClass(const EmeaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COMMISSION.DISCOUNTBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCommissionRater::rateCommissionByClass(const EmeaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_COMMISSION.COMMISSIONBYCLASS", 0.85);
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

}  // namespace qnm::pricing
