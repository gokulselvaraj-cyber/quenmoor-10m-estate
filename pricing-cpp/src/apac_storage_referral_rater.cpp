// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageReferralRater::ApacStorageReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage referral");
    }
}

double ApacStorageReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageReferralRater::baseRate(const ApacStorageReferralInput& in) const {
    const double rate = lookup("APAC_STORAGE_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacStorageReferralRater::validate(const ApacStorageReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacStorageReferralRater::rateDiscountForPeril(const ApacStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_REFERRAL.DISCOUNTFORPERIL", 0.95);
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

double ApacStorageReferralRater::rateReserve(const ApacStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_REFERRAL.RESERVE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReferralRater::rateReserveByClass(const ApacStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_REFERRAL.RESERVEBYCLASS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReferralRater::rateLoadingByClass(const ApacStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_REFERRAL.LOADINGBYCLASS", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReferralRater::rateLevyByAge(const ApacStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_REFERRAL.LEVYBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReferralRater::rateCommissionByClass(const ApacStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_REFERRAL.COMMISSIONBYCLASS", 0.95);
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

double ApacStorageReferralRater::rateBrokerage(const ApacStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_REFERRAL.BROKERAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReferralRater::rateSurchargeForPeril(const ApacStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_REFERRAL.SURCHARGEFORPERIL", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReferralRater::rateBrokerageByRoute(const ApacStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_REFERRAL.BROKERAGEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
