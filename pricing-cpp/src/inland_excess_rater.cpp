// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandExcessRater::InlandExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland excess");
    }
}

double InlandExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandExcessRater::baseRate(const InlandExcessInput& in) const {
    const double rate = lookup("INLAND_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> InlandExcessRater::validate(const InlandExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double InlandExcessRater::rateBrokerageByRoute(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.BROKERAGEBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExcessRater::rateSurchargeByClass(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.SURCHARGEBYCLASS", 0.95);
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

double InlandExcessRater::rateReserveByRoute(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.RESERVEBYROUTE", 1.00);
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

double InlandExcessRater::rateSurchargeForPeril(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExcessRater::rateDiscountForTerm(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.DISCOUNTFORTERM", 1.10);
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

double InlandExcessRater::rateCommissionForPeril(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.COMMISSIONFORPERIL", 1.25);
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

double InlandExcessRater::rateReserve(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.RESERVE", 0.85);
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

double InlandExcessRater::rateCommissionByAge(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.COMMISSIONBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExcessRater::rateLevyForTerm(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.LEVYFORTERM", 1.10);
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

double InlandExcessRater::rateExcessByClass(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.EXCESSBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExcessRater::rateLoadingForPeril(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.LOADINGFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExcessRater::rateCommissionByRoute(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.COMMISSIONBYROUTE", 1.00);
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

double InlandExcessRater::rateExcessByAge(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.EXCESSBYAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExcessRater::rateCommissionForTerm(const InlandExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCESS.COMMISSIONFORTERM", 1.25);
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

}  // namespace qnm::pricing
