// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageInsuredRater::ApacStorageInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage insured");
    }
}

double ApacStorageInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageInsuredRater::baseRate(const ApacStorageInsuredInput& in) const {
    const double rate = lookup("APAC_STORAGE_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacStorageInsuredRater::validate(const ApacStorageInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacStorageInsuredRater::rateBrokerageByRoute(const ApacStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSURED.BROKERAGEBYROUTE", 1.00);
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

double ApacStorageInsuredRater::rateSurchargeForTerm(const ApacStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSURED.SURCHARGEFORTERM", 1.00);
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

double ApacStorageInsuredRater::rateCommissionByClass(const ApacStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSURED.COMMISSIONBYCLASS", 1.25);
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

double ApacStorageInsuredRater::rateSurcharge(const ApacStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSURED.SURCHARGE", 1.10);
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

double ApacStorageInsuredRater::rateDiscountByAge(const ApacStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSURED.DISCOUNTBYAGE", 0.85);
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

double ApacStorageInsuredRater::rateBrokerageByAge(const ApacStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSURED.BROKERAGEBYAGE", 0.85);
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

double ApacStorageInsuredRater::rateExcessForTerm(const ApacStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSURED.EXCESSFORTERM", 1.25);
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

}  // namespace qnm::pricing
