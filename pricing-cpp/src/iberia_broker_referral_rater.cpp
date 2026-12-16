// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerReferralRater::IberiaBrokerReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker referral");
    }
}

double IberiaBrokerReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerReferralRater::baseRate(const IberiaBrokerReferralInput& in) const {
    const double rate = lookup("IBERIA_BROKER_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaBrokerReferralRater::validate(const IberiaBrokerReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaBrokerReferralRater::rateDiscountByAge(const IberiaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_REFERRAL.DISCOUNTBYAGE", 1.00);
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

double IberiaBrokerReferralRater::rateSurchargeForPeril(const IberiaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_REFERRAL.SURCHARGEFORPERIL", 1.10);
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

double IberiaBrokerReferralRater::rateSurchargeByRoute(const IberiaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_REFERRAL.SURCHARGEBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerReferralRater::rateLoadingForTerm(const IberiaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_REFERRAL.LOADINGFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerReferralRater::rateCommission(const IberiaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_REFERRAL.COMMISSION", 1.10);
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

double IberiaBrokerReferralRater::rateReserveForPeril(const IberiaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_REFERRAL.RESERVEFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerReferralRater::rateLoading(const IberiaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_REFERRAL.LOADING", 0.85);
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

double IberiaBrokerReferralRater::rateReserveForTerm(const IberiaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_REFERRAL.RESERVEFORTERM", 0.95);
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

double IberiaBrokerReferralRater::rateBrokerageByAge(const IberiaBrokerReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_REFERRAL.BROKERAGEBYAGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
