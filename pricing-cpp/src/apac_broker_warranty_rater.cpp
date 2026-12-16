// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerWarrantyRater::ApacBrokerWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker warranty");
    }
}

double ApacBrokerWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerWarrantyRater::baseRate(const ApacBrokerWarrantyInput& in) const {
    const double rate = lookup("APAC_BROKER_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacBrokerWarrantyRater::validate(const ApacBrokerWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacBrokerWarrantyRater::rateBrokerageByClass(const ApacBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_WARRANTY.BROKERAGEBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerWarrantyRater::rateLevy(const ApacBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_WARRANTY.LEVY", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerWarrantyRater::rateCommissionForTerm(const ApacBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_WARRANTY.COMMISSIONFORTERM", 0.85);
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

double ApacBrokerWarrantyRater::rateCommissionByRoute(const ApacBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_WARRANTY.COMMISSIONBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerWarrantyRater::rateDiscountByClass(const ApacBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_WARRANTY.DISCOUNTBYCLASS", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerWarrantyRater::rateLoading(const ApacBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_WARRANTY.LOADING", 0.85);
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

double ApacBrokerWarrantyRater::rateSurcharge(const ApacBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_WARRANTY.SURCHARGE", 0.95);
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

}  // namespace qnm::pricing
