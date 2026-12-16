// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetCessionRater::IberiaFleetCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet cession");
    }
}

double IberiaFleetCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetCessionRater::baseRate(const IberiaFleetCessionInput& in) const {
    const double rate = lookup("IBERIA_FLEET_CESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaFleetCessionRater::validate(const IberiaFleetCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaFleetCessionRater::rateCommissionByAge(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.COMMISSIONBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCessionRater::rateReserveByClass(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.RESERVEBYCLASS", 1.10);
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

double IberiaFleetCessionRater::rateReserveByRoute(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.RESERVEBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCessionRater::rateLevyByAge(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.LEVYBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCessionRater::rateBrokerageForTerm(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.BROKERAGEFORTERM", 0.85);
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

double IberiaFleetCessionRater::rateBrokerage(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.BROKERAGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCessionRater::rateReserve(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.RESERVE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCessionRater::rateLevyForTerm(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.LEVYFORTERM", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCessionRater::rateLoadingByAge(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.LOADINGBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCessionRater::rateDiscountForTerm(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.DISCOUNTFORTERM", 1.00);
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

double IberiaFleetCessionRater::rateCommission(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.COMMISSION", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCessionRater::rateBrokerageForPeril(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCessionRater::rateLoading(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.LOADING", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCessionRater::rateExcessByRoute(const IberiaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_CESSION.EXCESSBYROUTE", 0.85);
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
