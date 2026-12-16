// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerWarrantyRater::AmerBrokerWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker warranty");
    }
}

double AmerBrokerWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerWarrantyRater::baseRate(const AmerBrokerWarrantyInput& in) const {
    const double rate = lookup("AMER_BROKER_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerBrokerWarrantyRater::validate(const AmerBrokerWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerBrokerWarrantyRater::rateCommissionForTerm(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.COMMISSIONFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerWarrantyRater::rateLoadingForTerm(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.LOADINGFORTERM", 1.00);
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

double AmerBrokerWarrantyRater::rateCommissionByClass(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.COMMISSIONBYCLASS", 1.10);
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

double AmerBrokerWarrantyRater::rateSurchargeByClass(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.SURCHARGEBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerWarrantyRater::rateReserve(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.RESERVE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerWarrantyRater::rateLoading(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.LOADING", 1.10);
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

double AmerBrokerWarrantyRater::rateExcess(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.EXCESS", 1.00);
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

double AmerBrokerWarrantyRater::rateReserveForTerm(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.RESERVEFORTERM", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerWarrantyRater::rateLevy(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.LEVY", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerWarrantyRater::rateBrokerage(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.BROKERAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerWarrantyRater::rateLoadingByRoute(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.LOADINGBYROUTE", 0.85);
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

double AmerBrokerWarrantyRater::rateSurchargeForPeril(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.SURCHARGEFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerWarrantyRater::rateExcessForTerm(const AmerBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_WARRANTY.EXCESSFORTERM", 1.10);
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

}  // namespace qnm::pricing
