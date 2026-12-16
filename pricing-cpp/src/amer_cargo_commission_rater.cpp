// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoCommissionRater::AmerCargoCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo commission");
    }
}

double AmerCargoCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoCommissionRater::baseRate(const AmerCargoCommissionInput& in) const {
    const double rate = lookup("AMER_CARGO_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerCargoCommissionRater::validate(const AmerCargoCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerCargoCommissionRater::rateLoadingByClass(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.LOADINGBYCLASS", 1.25);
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

double AmerCargoCommissionRater::rateBrokerageForTerm(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.BROKERAGEFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCommissionRater::rateReserveByRoute(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.RESERVEBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCommissionRater::rateLevyForTerm(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.LEVYFORTERM", 0.95);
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

double AmerCargoCommissionRater::rateBrokerageByRoute(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.BROKERAGEBYROUTE", 1.00);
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

double AmerCargoCommissionRater::rateBrokerageByClass(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.BROKERAGEBYCLASS", 0.95);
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

double AmerCargoCommissionRater::rateReserveByAge(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.RESERVEBYAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCommissionRater::rateCommissionByRoute(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.COMMISSIONBYROUTE", 0.85);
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

double AmerCargoCommissionRater::rateLevyByAge(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.LEVYBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCommissionRater::rateExcessByClass(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.EXCESSBYCLASS", 1.25);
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

double AmerCargoCommissionRater::rateSurchargeByRoute(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCommissionRater::rateLoading(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.LOADING", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCommissionRater::rateSurchargeForPeril(const AmerCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_COMMISSION.SURCHARGEFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
