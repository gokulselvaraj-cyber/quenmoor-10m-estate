// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetExcessRater::IberiaFleetExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet excess");
    }
}

double IberiaFleetExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetExcessRater::baseRate(const IberiaFleetExcessInput& in) const {
    const double rate = lookup("IBERIA_FLEET_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaFleetExcessRater::validate(const IberiaFleetExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaFleetExcessRater::rateExcessByAge(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.EXCESSBYAGE", 0.85);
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

double IberiaFleetExcessRater::rateSurchargeByClass(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.SURCHARGEBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExcessRater::rateBrokerageByRoute(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.BROKERAGEBYROUTE", 1.25);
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

double IberiaFleetExcessRater::rateDiscountByRoute(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.DISCOUNTBYROUTE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExcessRater::rateSurchargeForTerm(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.SURCHARGEFORTERM", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExcessRater::rateLoadingForPeril(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.LOADINGFORPERIL", 1.25);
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

double IberiaFleetExcessRater::rateSurcharge(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.SURCHARGE", 0.95);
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

double IberiaFleetExcessRater::rateDiscountByAge(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.DISCOUNTBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExcessRater::rateLevyByRoute(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.LEVYBYROUTE", 1.10);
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

double IberiaFleetExcessRater::rateCommissionForPeril(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.COMMISSIONFORPERIL", 1.00);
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

double IberiaFleetExcessRater::rateLevyForTerm(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.LEVYFORTERM", 0.95);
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

double IberiaFleetExcessRater::rateBrokerageByClass(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.BROKERAGEBYCLASS", 1.00);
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

double IberiaFleetExcessRater::rateBrokerageForTerm(const IberiaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCESS.BROKERAGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
