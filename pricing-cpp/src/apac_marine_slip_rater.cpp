// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineSlipRater::ApacMarineSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine slip");
    }
}

double ApacMarineSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineSlipRater::baseRate(const ApacMarineSlipInput& in) const {
    const double rate = lookup("APAC_MARINE_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacMarineSlipRater::validate(const ApacMarineSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacMarineSlipRater::rateLevyByRoute(const ApacMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SLIP.LEVYBYROUTE", 0.85);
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

double ApacMarineSlipRater::rateSurchargeByClass(const ApacMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SLIP.SURCHARGEBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSlipRater::rateLoadingByAge(const ApacMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SLIP.LOADINGBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSlipRater::rateCommissionByRoute(const ApacMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SLIP.COMMISSIONBYROUTE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSlipRater::rateExcessByAge(const ApacMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SLIP.EXCESSBYAGE", 0.95);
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

double ApacMarineSlipRater::rateLevyByAge(const ApacMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SLIP.LEVYBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSlipRater::rateExcessByRoute(const ApacMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SLIP.EXCESSBYROUTE", 0.95);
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

double ApacMarineSlipRater::rateDiscount(const ApacMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SLIP.DISCOUNT", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSlipRater::rateCommission(const ApacMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SLIP.COMMISSION", 0.85);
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

double ApacMarineSlipRater::rateDiscountByClass(const ApacMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SLIP.DISCOUNTBYCLASS", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSlipRater::rateBrokerageByRoute(const ApacMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SLIP.BROKERAGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
