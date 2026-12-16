// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageReferralRater::StorageReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage referral");
    }
}

double StorageReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageReferralRater::baseRate(const StorageReferralInput& in) const {
    const double rate = lookup("STORAGE_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> StorageReferralRater::validate(const StorageReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double StorageReferralRater::rateBrokerageByClass(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.BROKERAGEBYCLASS", 0.85);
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

double StorageReferralRater::rateExcessForTerm(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.EXCESSFORTERM", 1.10);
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

double StorageReferralRater::rateExcessByClass(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.EXCESSBYCLASS", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReferralRater::rateSurcharge(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.SURCHARGE", 1.10);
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

double StorageReferralRater::rateCommissionByRoute(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.COMMISSIONBYROUTE", 1.25);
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

double StorageReferralRater::rateDiscountByAge(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.DISCOUNTBYAGE", 0.95);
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

double StorageReferralRater::rateReserveByRoute(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.RESERVEBYROUTE", 0.85);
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

double StorageReferralRater::rateCommissionByClass(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.COMMISSIONBYCLASS", 1.00);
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

double StorageReferralRater::rateExcess(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.EXCESS", 1.10);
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

double StorageReferralRater::rateBrokerage(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.BROKERAGE", 0.95);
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

double StorageReferralRater::rateReserve(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.RESERVE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageReferralRater::rateLevyForPeril(const StorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_REFERRAL.LEVYFORPERIL", 1.00);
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

}  // namespace qnm::pricing
