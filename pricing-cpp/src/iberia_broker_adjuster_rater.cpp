// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerAdjusterRater::IberiaBrokerAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker adjuster");
    }
}

double IberiaBrokerAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerAdjusterRater::baseRate(const IberiaBrokerAdjusterInput& in) const {
    const double rate = lookup("IBERIA_BROKER_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaBrokerAdjusterRater::validate(const IberiaBrokerAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaBrokerAdjusterRater::rateReserveByRoute(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.RESERVEBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerAdjusterRater::rateSurchargeForPeril(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.SURCHARGEFORPERIL", 0.85);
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

double IberiaBrokerAdjusterRater::rateLevyForTerm(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.LEVYFORTERM", 1.10);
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

double IberiaBrokerAdjusterRater::rateExcessByAge(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.EXCESSBYAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerAdjusterRater::rateDiscount(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.DISCOUNT", 0.95);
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

double IberiaBrokerAdjusterRater::rateCommissionByAge(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.COMMISSIONBYAGE", 0.95);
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

double IberiaBrokerAdjusterRater::rateDiscountByAge(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.DISCOUNTBYAGE", 1.10);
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

double IberiaBrokerAdjusterRater::rateSurchargeByAge(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.SURCHARGEBYAGE", 0.85);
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

double IberiaBrokerAdjusterRater::rateLoadingForPeril(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.LOADINGFORPERIL", 1.00);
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

double IberiaBrokerAdjusterRater::rateExcessForTerm(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.EXCESSFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerAdjusterRater::rateReserve(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.RESERVE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerAdjusterRater::rateSurchargeForTerm(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.SURCHARGEFORTERM", 0.85);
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

double IberiaBrokerAdjusterRater::rateSurchargeByClass(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.SURCHARGEBYCLASS", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerAdjusterRater::rateExcess(const IberiaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ADJUSTER.EXCESS", 1.25);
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

}  // namespace qnm::pricing
