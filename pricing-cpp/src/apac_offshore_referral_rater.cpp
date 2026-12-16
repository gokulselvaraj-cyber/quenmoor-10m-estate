// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreReferralRater::ApacOffshoreReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore referral");
    }
}

double ApacOffshoreReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreReferralRater::baseRate(const ApacOffshoreReferralInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_REFERRAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacOffshoreReferralRater::validate(const ApacOffshoreReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacOffshoreReferralRater::rateDiscountForPeril(const ApacOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_REFERRAL.DISCOUNTFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreReferralRater::rateCommission(const ApacOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_REFERRAL.COMMISSION", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreReferralRater::rateLoadingForPeril(const ApacOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_REFERRAL.LOADINGFORPERIL", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreReferralRater::rateReserveByRoute(const ApacOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_REFERRAL.RESERVEBYROUTE", 1.10);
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

double ApacOffshoreReferralRater::rateCommissionByClass(const ApacOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_REFERRAL.COMMISSIONBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreReferralRater::rateExcessByClass(const ApacOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_REFERRAL.EXCESSBYCLASS", 1.00);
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

}  // namespace qnm::pricing
