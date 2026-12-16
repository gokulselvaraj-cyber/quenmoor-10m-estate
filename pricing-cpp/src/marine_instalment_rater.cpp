// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineInstalmentRater::MarineInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine instalment");
    }
}

double MarineInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineInstalmentRater::baseRate(const MarineInstalmentInput& in) const {
    const double rate = lookup("MARINE_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> MarineInstalmentRater::validate(const MarineInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double MarineInstalmentRater::rateExcessByAge(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.EXCESSBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInstalmentRater::rateLoadingByClass(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.LOADINGBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInstalmentRater::rateDiscountForTerm(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.DISCOUNTFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInstalmentRater::rateReserveByRoute(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.RESERVEBYROUTE", 1.25);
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

double MarineInstalmentRater::rateLoading(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.LOADING", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInstalmentRater::rateBrokerageByRoute(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.BROKERAGEBYROUTE", 1.25);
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

double MarineInstalmentRater::rateLevy(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.LEVY", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInstalmentRater::rateSurchargeForTerm(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.SURCHARGEFORTERM", 0.95);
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

double MarineInstalmentRater::rateReserveByClass(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.RESERVEBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInstalmentRater::rateLoadingForTerm(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.LOADINGFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineInstalmentRater::rateCommissionForPeril(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.COMMISSIONFORPERIL", 1.25);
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

double MarineInstalmentRater::rateSurchargeByRoute(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.SURCHARGEBYROUTE", 1.25);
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

double MarineInstalmentRater::rateDiscountForPeril(const MarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INSTALMENT.DISCOUNTFORPERIL", 1.25);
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

}  // namespace qnm::pricing
