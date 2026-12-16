// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerReferralRater::BrokerReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker referral");
    }
}

double BrokerReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerReferralRater::baseRate(const BrokerReferralInput& in) const {
    const double rate = lookup("BROKER_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> BrokerReferralRater::validate(const BrokerReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double BrokerReferralRater::rateExcessByAge(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.EXCESSBYAGE", 0.85);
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

double BrokerReferralRater::rateCommissionByClass(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.COMMISSIONBYCLASS", 1.10);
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

double BrokerReferralRater::rateReserveByClass(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.RESERVEBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReferralRater::rateReserveByAge(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.RESERVEBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReferralRater::rateSurcharge(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.SURCHARGE", 0.95);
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

double BrokerReferralRater::rateBrokerageForPeril(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.BROKERAGEFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReferralRater::rateLevyByClass(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.LEVYBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReferralRater::rateDiscountByRoute(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.DISCOUNTBYROUTE", 1.00);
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

double BrokerReferralRater::rateLoadingByAge(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.LOADINGBYAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReferralRater::rateExcessByClass(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.EXCESSBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReferralRater::rateCommissionForPeril(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.COMMISSIONFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReferralRater::rateBrokerage(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.BROKERAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReferralRater::rateSurchargeByClass(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.SURCHARGEBYCLASS", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReferralRater::rateReserveByRoute(const BrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_REFERRAL.RESERVEBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
