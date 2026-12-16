// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandSettlementRater::IberiaInlandSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland settlement");
    }
}

double IberiaInlandSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandSettlementRater::baseRate(const IberiaInlandSettlementInput& in) const {
    const double rate = lookup("IBERIA_INLAND_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaInlandSettlementRater::validate(const IberiaInlandSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaInlandSettlementRater::rateSurcharge(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.SURCHARGE", 1.00);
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

double IberiaInlandSettlementRater::rateLevy(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.LEVY", 0.95);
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

double IberiaInlandSettlementRater::rateSurchargeByAge(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.SURCHARGEBYAGE", 1.10);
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

double IberiaInlandSettlementRater::rateDiscount(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.DISCOUNT", 1.00);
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

double IberiaInlandSettlementRater::rateLevyByClass(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSettlementRater::rateReserveForTerm(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.RESERVEFORTERM", 1.10);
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

double IberiaInlandSettlementRater::rateExcessForTerm(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.EXCESSFORTERM", 1.00);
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

double IberiaInlandSettlementRater::rateCommissionByClass(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.COMMISSIONBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSettlementRater::rateLoadingForPeril(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.LOADINGFORPERIL", 0.85);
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

double IberiaInlandSettlementRater::rateExcess(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.EXCESS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSettlementRater::rateReserveByRoute(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.RESERVEBYROUTE", 1.25);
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

double IberiaInlandSettlementRater::rateDiscountByClass(const IberiaInlandSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SETTLEMENT.DISCOUNTBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
