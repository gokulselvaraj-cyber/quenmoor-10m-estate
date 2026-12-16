// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoCessionRater::IberiaCargoCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo cession");
    }
}

double IberiaCargoCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoCessionRater::baseRate(const IberiaCargoCessionInput& in) const {
    const double rate = lookup("IBERIA_CARGO_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaCargoCessionRater::validate(const IberiaCargoCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaCargoCessionRater::rateLoadingForPeril(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.LOADINGFORPERIL", 1.00);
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

double IberiaCargoCessionRater::rateExcessForPeril(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.EXCESSFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCessionRater::rateCommissionForPeril(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.COMMISSIONFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCessionRater::rateDiscountByClass(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.DISCOUNTBYCLASS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCessionRater::rateCommissionByRoute(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.COMMISSIONBYROUTE", 1.10);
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

double IberiaCargoCessionRater::rateSurchargeForPeril(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.SURCHARGEFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCessionRater::rateBrokerage(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.BROKERAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCessionRater::rateBrokerageForTerm(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.BROKERAGEFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCessionRater::rateCommissionByAge(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.COMMISSIONBYAGE", 1.10);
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

double IberiaCargoCessionRater::rateLoadingByRoute(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.LOADINGBYROUTE", 0.85);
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

double IberiaCargoCessionRater::rateDiscountByAge(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.DISCOUNTBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCessionRater::rateCommissionForTerm(const IberiaCargoCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CESSION.COMMISSIONFORTERM", 1.00);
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

}  // namespace qnm::pricing
