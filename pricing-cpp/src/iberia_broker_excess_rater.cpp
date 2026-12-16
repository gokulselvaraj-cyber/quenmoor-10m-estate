// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerExcessRater::IberiaBrokerExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker excess");
    }
}

double IberiaBrokerExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerExcessRater::baseRate(const IberiaBrokerExcessInput& in) const {
    const double rate = lookup("IBERIA_BROKER_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaBrokerExcessRater::validate(const IberiaBrokerExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaBrokerExcessRater::rateCommissionByRoute(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.COMMISSIONBYROUTE", 1.00);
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

double IberiaBrokerExcessRater::rateExcessByAge(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.EXCESSBYAGE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExcessRater::rateBrokerageForPeril(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.BROKERAGEFORPERIL", 0.95);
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

double IberiaBrokerExcessRater::rateLoadingByAge(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.LOADINGBYAGE", 0.85);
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

double IberiaBrokerExcessRater::rateDiscount(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.DISCOUNT", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExcessRater::rateSurchargeForPeril(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.SURCHARGEFORPERIL", 1.00);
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

double IberiaBrokerExcessRater::rateBrokerageByClass(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.BROKERAGEBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExcessRater::rateCommission(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.COMMISSION", 1.10);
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

double IberiaBrokerExcessRater::rateSurchargeForTerm(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.SURCHARGEFORTERM", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExcessRater::rateReserveByRoute(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.RESERVEBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExcessRater::rateLevyForPeril(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.LEVYFORPERIL", 0.85);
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

double IberiaBrokerExcessRater::rateExcessForPeril(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.EXCESSFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExcessRater::rateDiscountByAge(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.DISCOUNTBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExcessRater::rateSurchargeByRoute(const IberiaBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXCESS.SURCHARGEBYROUTE", 0.85);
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
