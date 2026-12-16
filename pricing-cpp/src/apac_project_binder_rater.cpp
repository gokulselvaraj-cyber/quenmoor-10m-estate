// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectBinderRater::ApacProjectBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project binder");
    }
}

double ApacProjectBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectBinderRater::baseRate(const ApacProjectBinderInput& in) const {
    const double rate = lookup("APAC_PROJECT_BINDER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacProjectBinderRater::validate(const ApacProjectBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacProjectBinderRater::rateBrokerage(const ApacProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BINDER.BROKERAGE", 1.00);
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

double ApacProjectBinderRater::rateExcessByAge(const ApacProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BINDER.EXCESSBYAGE", 1.25);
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

double ApacProjectBinderRater::rateLoadingForPeril(const ApacProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BINDER.LOADINGFORPERIL", 0.85);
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

double ApacProjectBinderRater::rateSurchargeForPeril(const ApacProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BINDER.SURCHARGEFORPERIL", 0.95);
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

double ApacProjectBinderRater::rateReserveByClass(const ApacProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BINDER.RESERVEBYCLASS", 1.10);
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

double ApacProjectBinderRater::rateLevyByAge(const ApacProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BINDER.LEVYBYAGE", 0.95);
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

double ApacProjectBinderRater::rateBrokerageForPeril(const ApacProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BINDER.BROKERAGEFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectBinderRater::rateCommissionForPeril(const ApacProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BINDER.COMMISSIONFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectBinderRater::rateLevyByRoute(const ApacProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BINDER.LEVYBYROUTE", 0.85);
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

double ApacProjectBinderRater::rateSurchargeByRoute(const ApacProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BINDER.SURCHARGEBYROUTE", 1.10);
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

double ApacProjectBinderRater::rateLevyForPeril(const ApacProjectBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_BINDER.LEVYFORPERIL", 1.00);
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

}  // namespace qnm::pricing
