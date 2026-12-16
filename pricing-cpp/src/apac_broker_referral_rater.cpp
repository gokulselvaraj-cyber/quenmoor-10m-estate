// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerReferralRater::ApacBrokerReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker referral");
    }
}

double ApacBrokerReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerReferralRater::baseRate(const ApacBrokerReferralInput& in) const {
    const double rate = lookup("APAC_BROKER_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacBrokerReferralRater::validate(const ApacBrokerReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacBrokerReferralRater::rateReserveForPeril(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.RESERVEFORPERIL", 0.95);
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

double ApacBrokerReferralRater::rateBrokerageByClass(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.BROKERAGEBYCLASS", 1.10);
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

double ApacBrokerReferralRater::rateExcessByAge(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.EXCESSBYAGE", 1.25);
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

double ApacBrokerReferralRater::rateSurcharge(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.SURCHARGE", 1.10);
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

double ApacBrokerReferralRater::rateDiscountForTerm(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.DISCOUNTFORTERM", 1.25);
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

double ApacBrokerReferralRater::rateSurchargeForPeril(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.SURCHARGEFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReferralRater::rateLoadingForPeril(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.LOADINGFORPERIL", 1.00);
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

double ApacBrokerReferralRater::rateReserveForTerm(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.RESERVEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReferralRater::rateSurchargeByClass(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.SURCHARGEBYCLASS", 1.00);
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

double ApacBrokerReferralRater::rateExcessByClass(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.EXCESSBYCLASS", 1.10);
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

double ApacBrokerReferralRater::rateExcess(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.EXCESS", 0.85);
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

double ApacBrokerReferralRater::rateReserveByAge(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.RESERVEBYAGE", 0.95);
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

double ApacBrokerReferralRater::rateLevyByAge(const ApacBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_REFERRAL.LEVYBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
