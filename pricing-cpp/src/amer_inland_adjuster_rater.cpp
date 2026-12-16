// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandAdjusterRater::AmerInlandAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland adjuster");
    }
}

double AmerInlandAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandAdjusterRater::baseRate(const AmerInlandAdjusterInput& in) const {
    const double rate = lookup("AMER_INLAND_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerInlandAdjusterRater::validate(const AmerInlandAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerInlandAdjusterRater::rateSurchargeForTerm(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.SURCHARGEFORTERM", 1.10);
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

double AmerInlandAdjusterRater::rateBrokerage(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.BROKERAGE", 0.95);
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

double AmerInlandAdjusterRater::rateExcessByAge(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.EXCESSBYAGE", 1.00);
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

double AmerInlandAdjusterRater::rateSurcharge(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.SURCHARGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAdjusterRater::rateCommissionForTerm(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.COMMISSIONFORTERM", 0.85);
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

double AmerInlandAdjusterRater::rateLoadingForTerm(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.LOADINGFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAdjusterRater::rateExcessByClass(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.EXCESSBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAdjusterRater::rateDiscountByRoute(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.DISCOUNTBYROUTE", 0.95);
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

double AmerInlandAdjusterRater::rateSurchargeForPeril(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.SURCHARGEFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAdjusterRater::rateDiscount(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.DISCOUNT", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAdjusterRater::rateReserveByRoute(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.RESERVEBYROUTE", 1.10);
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

double AmerInlandAdjusterRater::rateBrokerageForTerm(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.BROKERAGEFORTERM", 0.95);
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

double AmerInlandAdjusterRater::rateLevyByRoute(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.LEVYBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAdjusterRater::rateCommissionByClass(const AmerInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ADJUSTER.COMMISSIONBYCLASS", 0.85);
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

}  // namespace qnm::pricing
