// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerExcessRater::ApacBrokerExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker excess");
    }
}

double ApacBrokerExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerExcessRater::baseRate(const ApacBrokerExcessInput& in) const {
    const double rate = lookup("APAC_BROKER_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacBrokerExcessRater::validate(const ApacBrokerExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacBrokerExcessRater::rateCommissionForPeril(const ApacBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCESS.COMMISSIONFORPERIL", 1.00);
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

double ApacBrokerExcessRater::rateSurchargeForTerm(const ApacBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCESS.SURCHARGEFORTERM", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerExcessRater::rateLoading(const ApacBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCESS.LOADING", 1.10);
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

double ApacBrokerExcessRater::rateDiscountByAge(const ApacBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCESS.DISCOUNTBYAGE", 0.85);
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

double ApacBrokerExcessRater::rateLoadingByRoute(const ApacBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCESS.LOADINGBYROUTE", 0.85);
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

double ApacBrokerExcessRater::rateReserve(const ApacBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCESS.RESERVE", 0.85);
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

double ApacBrokerExcessRater::rateLevyForPeril(const ApacBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCESS.LEVYFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerExcessRater::rateSurchargeByRoute(const ApacBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCESS.SURCHARGEBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerExcessRater::rateDiscountForTerm(const ApacBrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXCESS.DISCOUNTFORTERM", 0.95);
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

}  // namespace qnm::pricing
