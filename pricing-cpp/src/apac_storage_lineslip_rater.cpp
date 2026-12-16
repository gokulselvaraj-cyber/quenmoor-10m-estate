// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageLineslipRater::ApacStorageLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage lineslip");
    }
}

double ApacStorageLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageLineslipRater::baseRate(const ApacStorageLineslipInput& in) const {
    const double rate = lookup("APAC_STORAGE_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacStorageLineslipRater::validate(const ApacStorageLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacStorageLineslipRater::rateSurchargeByClass(const ApacStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LINESLIP.SURCHARGEBYCLASS", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageLineslipRater::rateReserveByClass(const ApacStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LINESLIP.RESERVEBYCLASS", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageLineslipRater::rateDiscountForTerm(const ApacStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LINESLIP.DISCOUNTFORTERM", 0.85);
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

double ApacStorageLineslipRater::rateLoadingByAge(const ApacStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LINESLIP.LOADINGBYAGE", 1.10);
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

double ApacStorageLineslipRater::rateCommissionByAge(const ApacStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LINESLIP.COMMISSIONBYAGE", 1.00);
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

double ApacStorageLineslipRater::rateCommissionForTerm(const ApacStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LINESLIP.COMMISSIONFORTERM", 0.85);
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

double ApacStorageLineslipRater::rateDiscount(const ApacStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LINESLIP.DISCOUNT", 1.00);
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

double ApacStorageLineslipRater::rateBrokerageByAge(const ApacStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LINESLIP.BROKERAGEBYAGE", 0.85);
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

double ApacStorageLineslipRater::rateLoading(const ApacStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LINESLIP.LOADING", 1.10);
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

double ApacStorageLineslipRater::rateCommission(const ApacStorageLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_LINESLIP.COMMISSION", 0.95);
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

}  // namespace qnm::pricing
