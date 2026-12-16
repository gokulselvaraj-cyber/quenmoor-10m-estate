// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineExcessRater::ApacMarineExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine excess");
    }
}

double ApacMarineExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineExcessRater::baseRate(const ApacMarineExcessInput& in) const {
    const double rate = lookup("APAC_MARINE_EXCESS.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacMarineExcessRater::validate(const ApacMarineExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacMarineExcessRater::rateDiscountForTerm(const ApacMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCESS.DISCOUNTFORTERM", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExcessRater::rateReserveByAge(const ApacMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCESS.RESERVEBYAGE", 1.25);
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

double ApacMarineExcessRater::rateBrokerage(const ApacMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCESS.BROKERAGE", 0.85);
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

double ApacMarineExcessRater::rateLoadingForTerm(const ApacMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCESS.LOADINGFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExcessRater::rateDiscount(const ApacMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCESS.DISCOUNT", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExcessRater::rateSurchargeForPeril(const ApacMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCESS.SURCHARGEFORPERIL", 1.00);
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

double ApacMarineExcessRater::rateLoading(const ApacMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCESS.LOADING", 0.95);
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

double ApacMarineExcessRater::rateExcessForPeril(const ApacMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCESS.EXCESSFORPERIL", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineExcessRater::rateLoadingByClass(const ApacMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCESS.LOADINGBYCLASS", 1.00);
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

double ApacMarineExcessRater::rateSurchargeForTerm(const ApacMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_EXCESS.SURCHARGEFORTERM", 1.00);
    if (in.sum_insured > 1000) {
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
