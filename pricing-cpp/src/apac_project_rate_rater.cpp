// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectRateRater::ApacProjectRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project rate");
    }
}

double ApacProjectRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectRateRater::baseRate(const ApacProjectRateInput& in) const {
    const double rate = lookup("APAC_PROJECT_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacProjectRateRater::validate(const ApacProjectRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacProjectRateRater::rateLoadingForPeril(const ApacProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RATE.LOADINGFORPERIL", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRateRater::rateReserveByRoute(const ApacProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RATE.RESERVEBYROUTE", 1.00);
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

double ApacProjectRateRater::rateLevyByAge(const ApacProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RATE.LEVYBYAGE", 0.95);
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

double ApacProjectRateRater::rateDiscountByClass(const ApacProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RATE.DISCOUNTBYCLASS", 0.95);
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

double ApacProjectRateRater::rateBrokerageByRoute(const ApacProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RATE.BROKERAGEBYROUTE", 1.25);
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

double ApacProjectRateRater::rateBrokerageByAge(const ApacProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RATE.BROKERAGEBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRateRater::rateCommissionForPeril(const ApacProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RATE.COMMISSIONFORPERIL", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRateRater::rateReserveByAge(const ApacProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RATE.RESERVEBYAGE", 1.10);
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

double ApacProjectRateRater::rateBrokerage(const ApacProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RATE.BROKERAGE", 0.85);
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

double ApacProjectRateRater::rateDiscount(const ApacProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RATE.DISCOUNT", 1.10);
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

double ApacProjectRateRater::rateLoadingForTerm(const ApacProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RATE.LOADINGFORTERM", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
