// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreAccumulationRater::GulfOffshoreAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore accumulation");
    }
}

double GulfOffshoreAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreAccumulationRater::baseRate(const GulfOffshoreAccumulationInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> GulfOffshoreAccumulationRater::validate(const GulfOffshoreAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfOffshoreAccumulationRater::rateLevyByRoute(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.LEVYBYROUTE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateCommission(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.COMMISSION", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateDiscount(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.DISCOUNT", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateCommissionByRoute(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.COMMISSIONBYROUTE", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateDiscountByRoute(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.DISCOUNTBYROUTE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateLoadingByAge(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.LOADINGBYAGE", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateLoadingByRoute(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.LOADINGBYROUTE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateExcess(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.EXCESS", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateSurcharge(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.SURCHARGE", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateBrokerageForPeril(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.BROKERAGEFORPERIL", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateCommissionForTerm(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.COMMISSIONFORTERM", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateLevyForPeril(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.LEVYFORPERIL", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreAccumulationRater::rateCommissionByClass(const GulfOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_ACCUMULATION.COMMISSIONBYCLASS", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
