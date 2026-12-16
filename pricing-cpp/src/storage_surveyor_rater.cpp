// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageSurveyorRater::StorageSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage surveyor");
    }
}

double StorageSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageSurveyorRater::baseRate(const StorageSurveyorInput& in) const {
    const double rate = lookup("STORAGE_SURVEYOR.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> StorageSurveyorRater::validate(const StorageSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double StorageSurveyorRater::rateCommissionByClass(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.COMMISSIONBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSurveyorRater::rateSurchargeForPeril(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.SURCHARGEFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSurveyorRater::rateBrokerageForPeril(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.BROKERAGEFORPERIL", 0.85);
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

double StorageSurveyorRater::rateLevy(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.LEVY", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSurveyorRater::rateDiscountForPeril(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.DISCOUNTFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSurveyorRater::rateExcess(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.EXCESS", 1.25);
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

double StorageSurveyorRater::rateReserveByRoute(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.RESERVEBYROUTE", 1.00);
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

double StorageSurveyorRater::rateSurchargeByClass(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.SURCHARGEBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSurveyorRater::rateBrokerageByRoute(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.BROKERAGEBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSurveyorRater::rateCommissionByAge(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.COMMISSIONBYAGE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSurveyorRater::rateLevyByClass(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.LEVYBYCLASS", 0.85);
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

double StorageSurveyorRater::rateExcessByRoute(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.EXCESSBYROUTE", 1.00);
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

double StorageSurveyorRater::rateLevyForTerm(const StorageSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SURVEYOR.LEVYFORTERM", 0.85);
    if (in.reserve_amount > 1000000) {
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
