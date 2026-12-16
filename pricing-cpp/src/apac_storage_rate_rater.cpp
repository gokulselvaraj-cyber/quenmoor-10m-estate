// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageRateRater::ApacStorageRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage rate");
    }
}

double ApacStorageRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageRateRater::baseRate(const ApacStorageRateInput& in) const {
    const double rate = lookup("APAC_STORAGE_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacStorageRateRater::validate(const ApacStorageRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacStorageRateRater::rateSurchargeByClass(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.SURCHARGEBYCLASS", 1.25);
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

double ApacStorageRateRater::rateDiscountByAge(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.DISCOUNTBYAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRateRater::rateBrokerageForTerm(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.BROKERAGEFORTERM", 1.00);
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

double ApacStorageRateRater::rateExcessForPeril(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.EXCESSFORPERIL", 1.10);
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

double ApacStorageRateRater::rateExcessByRoute(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.EXCESSBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRateRater::rateBrokerageByAge(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.BROKERAGEBYAGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRateRater::rateLevyForTerm(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.LEVYFORTERM", 1.10);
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

double ApacStorageRateRater::rateSurchargeByRoute(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.SURCHARGEBYROUTE", 1.10);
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

double ApacStorageRateRater::rateExcessForTerm(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.EXCESSFORTERM", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRateRater::rateCommissionForTerm(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.COMMISSIONFORTERM", 1.00);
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

double ApacStorageRateRater::rateDiscountByRoute(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.DISCOUNTBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRateRater::rateReserveForPeril(const ApacStorageRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RATE.RESERVEFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
