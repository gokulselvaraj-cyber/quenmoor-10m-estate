// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageReferralRater::IberiaStorageReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage referral");
    }
}

double IberiaStorageReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageReferralRater::baseRate(const IberiaStorageReferralInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaStorageReferralRater::validate(const IberiaStorageReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaStorageReferralRater::rateReserveForPeril(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.RESERVEFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReferralRater::rateLevyForPeril(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.LEVYFORPERIL", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReferralRater::rateLevyByClass(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.LEVYBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReferralRater::rateBrokerageByRoute(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.BROKERAGEBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReferralRater::rateBrokerageForTerm(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.BROKERAGEFORTERM", 0.95);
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

double IberiaStorageReferralRater::rateCommissionByRoute(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.COMMISSIONBYROUTE", 1.10);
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

double IberiaStorageReferralRater::rateSurchargeByClass(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.SURCHARGEBYCLASS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReferralRater::rateReserveByClass(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.RESERVEBYCLASS", 0.95);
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

double IberiaStorageReferralRater::rateDiscountForPeril(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.DISCOUNTFORPERIL", 0.95);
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

double IberiaStorageReferralRater::rateDiscountByRoute(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.DISCOUNTBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReferralRater::rateCommissionForPeril(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.COMMISSIONFORPERIL", 1.25);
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

double IberiaStorageReferralRater::rateCommissionByAge(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.COMMISSIONBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageReferralRater::rateLoadingForTerm(const IberiaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_REFERRAL.LOADINGFORTERM", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
