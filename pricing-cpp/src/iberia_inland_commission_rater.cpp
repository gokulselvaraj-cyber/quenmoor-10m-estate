// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandCommissionRater::IberiaInlandCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland commission");
    }
}

double IberiaInlandCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandCommissionRater::baseRate(const IberiaInlandCommissionInput& in) const {
    const double rate = lookup("IBERIA_INLAND_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaInlandCommissionRater::validate(const IberiaInlandCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaInlandCommissionRater::rateExcessForTerm(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.EXCESSFORTERM", 0.95);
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

double IberiaInlandCommissionRater::rateReserveForTerm(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.RESERVEFORTERM", 0.95);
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

double IberiaInlandCommissionRater::rateLevyByAge(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.LEVYBYAGE", 1.10);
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

double IberiaInlandCommissionRater::rateSurchargeByRoute(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.SURCHARGEBYROUTE", 0.95);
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

double IberiaInlandCommissionRater::rateReserveForPeril(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.RESERVEFORPERIL", 1.00);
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

double IberiaInlandCommissionRater::rateSurchargeForPeril(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.SURCHARGEFORPERIL", 0.85);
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

double IberiaInlandCommissionRater::rateLoadingByAge(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.LOADINGBYAGE", 1.00);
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

double IberiaInlandCommissionRater::rateLevy(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.LEVY", 0.95);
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

double IberiaInlandCommissionRater::rateExcess(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.EXCESS", 1.00);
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

double IberiaInlandCommissionRater::rateBrokerageByRoute(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.BROKERAGEBYROUTE", 0.85);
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

double IberiaInlandCommissionRater::rateDiscount(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.DISCOUNT", 1.00);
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

double IberiaInlandCommissionRater::rateLevyForPeril(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.LEVYFORPERIL", 0.85);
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

double IberiaInlandCommissionRater::rateDiscountForPeril(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.DISCOUNTFORPERIL", 1.00);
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

double IberiaInlandCommissionRater::rateLoadingForPeril(const IberiaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_COMMISSION.LOADINGFORPERIL", 0.85);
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

}  // namespace qnm::pricing
